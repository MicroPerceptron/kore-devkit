# SPDX-License-Identifier: MPL-2.0
"""Check a standalone SDK. Requires Python 3.9+ and Clang."""
import argparse
import json
import os
from pathlib import Path
import re
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
INCLUDE = ROOT / 'include'
LOADER = {'dlopenat', 'dlsym', 'dlclose', 'dlerror'}
ENVIRONMENT = {'getenvat', 'setenvat', 'unsetenvat'}
WINDOW = {'kore_window_' + n for n in ('open', 'next', 'wake', 'frame', 'present',
                                       'request_close', 'close')}
TARGETS = {
    'x86_64': ['-mno-red-zone'],
    'aarch64': [],
    'riscv64': ['-march=rv64gc', '-mabi=lp64d'],
}


def require_equal(what, actual, expected):
    if actual != expected:
        raise SystemExit(f'{what}: missing {sorted(expected - actual)}, extra {sorted(actual - expected)}')


def declarations(cc, source):
    raw = subprocess.check_output([*cc, '-Xclang', '-ast-dump=json', '-fsyntax-only', '-'],
                                  input=source, text=True)

    def items(nodes):
        for node in nodes:
            if node['kind'] == 'LinkageSpecDecl':
                yield from items(node.get('inner', []))
            elif node['kind'] in ('FunctionDecl', 'VarDecl') and not node.get('isImplicit'):
                # Header-local definitions may have internal C++ linkage.
                if node.get('storageClass') != 'static' and node['mangledName'].startswith('_Z'):
                    raise SystemExit(f"lost C linkage: {node['name']}")
                yield node['name']

    return set(items(json.loads(raw)['inner']))


def check():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--library', type=Path, action='append', default=[],
                        help='check required exports in each specified libkore.so')
    parser.add_argument('--tls', action='store_true', help='require TLS exports too')
    parser.add_argument('--loader', action='store_true', help='require all four loader exports')
    parser.add_argument('--environment', action='store_true',
                        help='require all three environment directory exports')
    parser.add_argument('--deadlines', action='store_true',
                        help='require clocks, thread identities and deadline waits')
    parser.add_argument('--native', action='store_true', help='require heap growth and guarded stacks')
    parser.add_argument('--window', action='store_true', help='require window exports, kore_window_wake too')
    parser.add_argument('--desktop', action='store_true',
                        help='require the exports of Kore\'s desktop programs')
    parser.add_argument('--audio', action='store_true', help='require all audio endpoint exports')
    parser.add_argument('--compute', action='store_true',
                        help='require accelerator, synchronization, extended SPMD and math exports')
    args = parser.parse_args()
    if not args.library and (args.tls or args.loader or args.environment or args.compute
                             or args.native or args.deadlines or args.window or args.audio
                             or args.desktop):
        parser.error('--tls, --loader, --environment, --native, --deadlines, --window, --desktop, '
                     '--audio and --compute require --library')

    # The published reference is also the review list. No private source tree,
    # host libc or automatically discovered library exports feed this list.
    index = (ROOT / 'docs/api.md').read_text()
    headers = re.findall(r'\]\(\.\./include/([\w./]+\.h)\)', index)
    contents = {p.relative_to(INCLUDE).as_posix() for p in INCLUDE.rglob('*')
                if not p.is_dir() or p.is_symlink()}
    require_equal('header set', contents, set(headers))
    for path in [INCLUDE, *INCLUDE.rglob('*')]:
        if path.is_symlink():
            raise SystemExit(f'include tree contains a symlink: {path}')
        if path.is_file():
            for line in path.read_text().splitlines():
                if not re.match(r'\s*#\s*include\b', line):
                    continue
                inc = re.fullmatch(r'\s*#\s*include\s*(?:<([^>]+)>|"([^"]+)")\s*', line)
                if not inc:
                    raise SystemExit(f'{path}: expected a literal include')
                target = INCLUDE / inc[1] if inc[1] else path.parent / inc[2]
                if not target.resolve().is_relative_to(INCLUDE) or not target.is_file():
                    raise SystemExit(f'{path}: include outside SDK or missing: {line}')
    latest = re.search(r'^## (.+)$', (ROOT / 'CHANGELOG.md').read_text(), re.M)
    if not latest or not re.fullmatch(r'[0-9]+\.[0-9]+\.[0-9]+', latest[1]):
        raise SystemExit('expected an SDK version in the first changelog entry')
    number = latest[1]
    math = dict(re.findall(r'^\w+ (\w+)\([^)]*\) __asm__\("(\w+)"\);$',
                           (INCLUDE / 'math.h').read_text(), re.M))
    if not math or any(symbol != 'kore_math_' + name for name, symbol in math.items()):
        raise SystemExit('unexpected math binding')
    names = set(re.findall(r'`(\w+)\(\)`', index)) | {'stdout', 'stderr', '__errno_location'}
    require_equal('loader API', names & LOADER, LOADER)
    require_equal('environment API', names & ENVIRONMENT, ENVIRONMENT)
    if names & {'open', 'opendir', 'dlopen'}:
        raise SystemExit('unscoped open function in public API')
    if names & {'getenv', 'setenv', 'unsetenv', 'putenv', 'environ', 'secure_getenv'}:
        raise SystemExit('ambient environment function in public API')
    aliases = set(re.findall(r'`(pthread_\w+)`', index))
    actual = set(re.findall(r'^#define (pthread_\w+)', (INCLUDE / 'kore/pthread.h').read_text(), re.M))
    require_equal('thread aliases', actual, aliases)
    # Spica imports one printable, LF-delimited guide under a unique skill name.
    skill = (ROOT / 'SKILL.md').read_bytes()
    guide = re.fullmatch(rb'---\nname: kore-sdk\ndescription: ([^<>`\n]{1,120})'
                         rb'\n---\n(.*)', skill, re.S)
    if (len(skill) > 4096 or re.search(rb'[^ -~\n]', skill) or not guide
            or guide[1].strip() != guide[1] or not guide[2].strip()):
        raise SystemExit('SKILL.md does not fit the Spica skill format')
    examples = sorted((ROOT / 'examples').rglob('*.c'))
    for page in [*ROOT.glob('*.md'), *ROOT.glob('docs/*.md')]:
        for url in re.findall(r'\]\(([^)]+)\)', page.read_text()):
            target = (page.parent / url).resolve()
            if not target.is_relative_to(ROOT) or not target.is_file():
                raise SystemExit(f'{page.name}: missing local link {url}')

    with tempfile.TemporaryDirectory() as work:
        for arch, flags in TARGETS.items():
            common = [os.getenv('CLANG', 'clang'), '-target', arch + '-unknown-none-elf', *flags,
                      '-ffreestanding', '-fPIC', '-nostdinc', '-I', str(INCLUDE),
                      '-Wall', '-Wextra', '-Werror']
            cc = [*common, '-std=c11', '-x', 'c']
            cpp = [*common, '-std=c++17', '-pedantic-errors', '-fno-rtti', '-fno-exceptions',
                   '-fno-stack-protector', '-x', 'c++']
            major, minor, patch = number.split('.')
            probe = ('#include <kore/sdk.h>\n'
                     f'_Static_assert(KORE_SDK_VERSION_MAJOR == {major} && '
                     f'KORE_SDK_VERSION_MINOR == {minor} && KORE_SDK_VERSION_PATCH == {patch}, '
                     '"SDK header and changelog disagree");\n'
                     f'_Static_assert(__builtin_strcmp(KORE_SDK_VERSION_STRING, "{number}") == 0, '
                     '"inconsistent SDK version");\n')
            subprocess.run([*cc, '-fsyntax-only', '-'], input=probe, text=True, check=True)
            units = []
            for header in headers:
                line = f'#include <{header}>\n'
                unit = Path(work) / (header.replace('/', '-') + '.c')
                unit.write_text(line * 2)
                units.append(unit)
            for compiler in (cc, cpp):
                subprocess.run([*compiler, '-fsyntax-only', *units, ROOT / 'tests/abi.c'], check=True)
                for order in (units, reversed(units)):
                    found = declarations(compiler, ''.join(p.read_text() for p in order))
                    require_equal(f'{arch} declarations', found, names | {'__kore_fp_bits'})
            # Force address-taking for every binding. This catches lost asm
            # names even when a compiler could constant-fold a particular call.
            probe = '#include <math.h>\n' + ''.join(
                f'__typeof__(&{name}) probe_{name} = &{name};\n' for name in math)
            for compiler in (cc, cpp):
                ir = subprocess.check_output([*compiler, '-S', '-emit-llvm', '-o', '-', '-'],
                                             input=probe, text=True)
                require_equal(f'{arch} math linkage', set(re.findall(r'^declare .*?@(\w+)\(', ir, re.M)),
                              set(math.values()))
            for example in [*examples, ROOT / 'tests/compute.c']:
                subprocess.run([*cc, '-c', example, '-o', Path(work) / example.with_suffix('.o').name],
                               check=True)
            subprocess.run([*cpp, '-O2', '-c', ROOT / 'examples/hello.cc',
                            '-o', Path(work) / 'hello-cpp.o'], check=True)
            # Hosted main has implicit C linkage. Freestanding targets need
            # explicit linkage so the startup object can resolve the same name.
            for mode in ('-ffreestanding', '-fhosted'):
                flags = [mode if opt == '-ffreestanding' else opt for opt in cpp]
                ir = subprocess.check_output([*flags, '-Wmain', '-O2', '-S', '-emit-llvm',
                                              ROOT / 'examples/hello.cc', '-o', '-'], text=True)
                if not re.search(r'^define .* @main\(', ir, re.MULTILINE):
                    raise SystemExit(f'{arch} {mode}: missing unmangled main')
            print(f'{arch}: {len(headers)} headers and ABI in C11/C++17, '
                  f'{len(examples)} C sources and hello.cc passed')

    for library in args.library:
        lines = subprocess.check_output(['llvm-nm', '-D', '--defined-only', '--format=just-symbols',
                                         library], text=True)
        # Header inlines, separately linked PCI names and the C startup archive.
        other = set('htons htonl ntohs ntohl kore_pci_device_name kore_pci_vendor_name '
                    'exit _Exit atexit memcpy memmove memset memcmp strlen'.split())
        required = {n for n in names - other if args.tls or not n.startswith('kore_tls_')}
        required = (required - math.keys()) | set(math.values())
        required |= aliases - {'pthread_cleanup_push', 'pthread_cleanup_pop'}
        exports = set(lines.split())
        if not args.loader and not exports.intersection(LOADER):
            required -= LOADER
        # An earlier runtime has none of the three. A partial set is rejected.
        if not args.environment and not exports.intersection(ENVIRONMENT):
            required -= ENVIRONMENT
        deadlines = {'clock_gettime', 'time', 'kore_thread_identity',
                     'kore_thread_handle_identity', 'kore_thread_cond_wait_until'}
        if not args.deadlines and not exports.intersection(deadlines):
            required -= deadlines
        audio = {n for n in required if n.startswith('kore_audio_endpoint_')}
        if not args.audio and not exports.intersection(audio):
            required -= audio
        # Original NPU, thread lifecycle and joined dispatch are in the base.
        # Even without --compute, reject a partially present extension.
        compute = {n for n in required if n.startswith(('kore_gpu_', 'kore_accel_', 'kore_math_'))
                   or (n.startswith('kore_spmd_') and n != 'kore_spmd_dispatch')
                   or re.match(r'(kore_thread|pthread)_(barrier|cond|mutex|rwlock)_', n)}
        if not args.compute and not exports.intersection(compute):
            required -= compute
        native = {'kore_program_alloc', 'kore_with_guarded_stack'}
        if not args.native and not exports.intersection(native):
            required -= native
        # These came in steps after the first windows. An earlier runtime has some.
        desktop = {n for n in required if n == 'kore_fs_locate'
                   or n.startswith(('kore_files_', 'kore_terminal_', 'kore_machine_',
                                    'kore_power_', 'kore_wifi_'))
                   or (n.startswith('kore_window_') and n not in WINDOW)}
        if not args.desktop:
            required -= desktop
        window = {n for n in required if n in WINDOW}
        if not args.window:
            # The wake came later than the rest.
            required -= window if not exports.intersection(window) else {'kore_window_wake'}
        if missing := required - exports:
            raise SystemExit(f'{library}: missing {sorted(missing)}')
        print(f'{library}: {len(required)} required exports found')


if __name__ == '__main__':
    check()
