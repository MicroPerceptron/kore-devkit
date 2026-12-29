# SPDX-License-Identifier: MPL-2.0
"""Verify the installed SDK with Zig 0.16.0, Clang and nm. No Kore tree needed."""
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
MODULE = ROOT / 'bindings/zig/kore.zig'
ABI = MODULE.with_name('abi.zig').read_text()


def layout(arch):
    """Ask Clang for target layout without running a cross-built executable."""
    checks = []
    records = re.findall(r'^pub const (\w+) = extern (struct|union) \{(.*?)^\};', ABI, re.S | re.M)
    stat = re.search(r'^pub const struct_stat = .*?^\};', ABI, re.S | re.M)[0]
    records.append(('struct_stat', 'struct', stat))
    records.append(('va_list', '', ''))
    for name, kind, body in records:
        ctype = name.replace('struct_', 'struct ', 1)
        checks.append((f'sizeof({ctype})', f'@sizeOf(c.{name})'))
        checks.append((f'_Alignof({ctype})', f'@alignOf(c.{name})'))
        if kind == 'struct':
            for field in sorted(set(re.findall(r'^\s+@?"?(\w+)"?: ', body, re.M))):
                if name == 'struct_stat' and field.startswith('__'):
                    continue
                checks.append((f'offsetof({ctype}, {field})', f'@offsetOf(c.{name}, "{field}")'))
    # Include every numeric VIO and PCM macro. Record layout alone would
    # miss a stale operation code or mismatched model ID.
    macros = ['O_DIRECTORY', 'O_NOFOLLOW', 'CHAR_MAX', 'WCHAR_MAX', 'WINT_MAX']
    for name in ('program.h', 'vio_accel.h', 'vio_sound.h', 'audio.h'):
        header = (ROOT / 'include/kore' / name).read_text()
        macros.extend(re.findall(r'^#define (KORE_(?:VIO|AUDIO|SOUND|ACCEL)_\w+) [0-9(]', header, re.M))
    for macro in macros:
        checks.append((macro, f'c.{macro}'))
    # Compiler-specific C11 atomics have no ABI functions. Zig uses
    # @atomicLoad and friends, never ordinary aliases for _Atomic objects.
    headers = sorted((ROOT / 'include').rglob('*.h'))
    headers.remove(ROOT / 'include/stdatomic.h')
    source = ''.join(f'#include <{p.relative_to(ROOT / "include")}>\n' for p in headers
                     if p != ROOT / 'include/kore/stdlib.h')
    cc = [os.getenv('CLANG', 'clang'), '-target', arch + '-unknown-none-elf',
          '-std=c11', '-ffreestanding', '-nostdinc', '-Iinclude', '-x', 'c']
    raw = subprocess.check_output([*cc, '-Xclang', '-ast-dump=json', '-fsyntax-only', '-'],
                                  cwd=ROOT, text=True, input=source)
    typedefs = {n['name'] for n in json.loads(raw)['inner']
                if n['kind'] == 'TypedefDecl' and not n.get('isImplicit')}
    missing = typedefs - set(re.findall(r'^pub const (\w+) = ', ABI, re.M))
    if missing:
        raise SystemExit(f'{arch}: missing typedefs {sorted(missing)}')
    source += 'const unsigned long layout[] = {' + ','.join(c for c, _ in checks) + '};'
    ir = subprocess.check_output([*cc, '-S', '-emit-llvm', '-', '-o', '-'],
                                 cwd=ROOT, text=True, input=source)
    line = next(line for line in ir.splitlines() if line.startswith('@layout ='))
    values = re.findall(r'i64 (\d+)', line)
    if len(values) != len(checks):
        raise SystemExit('unexpected target layout output')
    return ''.join(f'if ({z} != {v}) @compileError("{expr}");\n'
                   for (expr, z), v in zip(checks, values))


def main():
    index = (ROOT / 'docs/api.md').read_text()
    names = set(re.findall(r'`(\w+)\(\)`', index)) | {'stdout', 'stderr', '__errno_location'}
    aliases = dict(re.findall(r'^#define (pthread_\w+) (\w+)$',
                              (ROOT / 'include/kore/pthread.h').read_text(), re.M))
    labels = dict(re.findall(r'^\w+ (\w+)\([^)]*\) __asm__\("(\w+)"\);$',
                             (ROOT / 'include/math.h').read_text(), re.M))
    expected = {labels.get(n, n) for n in names} - {'htonl', 'htons', 'ntohl', 'ntohs'}
    actual = set(re.findall(r'^pub extern (?:fn|const) (\w+)', ABI, re.M))
    if actual != expected:
        raise SystemExit(f'Zig extern mismatch: missing {expected - actual}, extra {actual - expected}')
    # The optional allocation header and pthread macros supply aliases.
    for name, target in aliases.items():
        if f'pub const {name} = {target};' not in ABI:
            raise SystemExit(f'incorrect pthread alias: {name}')
    optional = (ROOT / 'include/kore/stdlib.h').read_text()
    for name, target in re.findall(r'^#define (\w+) (\w+)$', optional, re.M):
        if target != 'kore_alloc_' + name or target not in actual:
            raise SystemExit(f'unexpected allocation alias: {name}')
    nm = shutil.which('llvm-nm') or 'nm'
    with tempfile.TemporaryDirectory() as tmp:
        source = Path(tmp) / 'probe.zig'
        obj = Path(tmp) / 'probe.o'
        for arch in ('x86_64', 'aarch64', 'riscv64'):
            code = '''const kore = @import("kore");
const c = kore.abi;
comptime {
    @setEvalBranchQuota(100000);
    for (@typeInfo(kore).@"struct".decls) |d| {
        const group = @field(kore, d.name);
        if (@TypeOf(group) == type and @typeInfo(group) == .@"struct") {
            for (@typeInfo(group).@"struct".decls) |m| _ = @TypeOf(@field(group, m.name));
        }
    }
    for (@typeInfo(c).@"struct".decls) |d| _ = @TypeOf(@field(c, d.name));
''' + layout(arch) + '}\n'
            refs = sorted(names | set(aliases))
            code += f'export const functions: [{len(refs)}]*const anyopaque = .{{\n'
            code += ''.join(f'@ptrCast(&c.{name}),\n' for name in refs) + '};\n'
            source.write_text(code)
            subprocess.run(['zig', 'build-obj', '-target', arch + '-freestanding', '-OReleaseSmall',
                            '-femit-bin=' + str(obj), '--dep', 'kore', '-Mroot=' + str(source),
                            '-Mkore=' + str(MODULE)], check=True)
            lines = subprocess.check_output([nm, '-u', obj], text=True).splitlines()
            missing = expected - {line.split()[-1] for line in lines if line.strip()}
            if missing:
                raise SystemExit(f'{arch}: missing object references {sorted(missing)}')
            print(f'{arch}: {len(expected)} externs, {len(aliases)} pthread aliases and C layout passed')
        # Compile the shipped example with the on-Kore backend. Substitute
        # only the host standard library, writable cache and output path.
        args = (ROOT / 'examples/sdk.rsp').read_text().split()
        for option in ('--zig-lib-dir', '--global-cache-dir'):
            pos = args.index(option)
            del args[pos:pos + 2]
        args[args.index('-femit-bin=sdk.o')] = '-femit-bin=' + str(obj)
        subprocess.run(['zig', 'build-obj', *args], cwd=ROOT, check=True)
    subprocess.run(['zig', 'test', '--dep', 'kore', '-Mroot=tests/zig_memory.zig',
                    '-Mkore=' + str(MODULE)], cwd=ROOT, check=True)


if __name__ == '__main__':
    main()
