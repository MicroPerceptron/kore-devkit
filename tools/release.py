# SPDX-License-Identifier: MPL-2.0
"""Build and check the offline Kore Devkit with Python 3.9+."""
import argparse
import hashlib
from pathlib import Path
import re
import stat
import subprocess
import sys
import tempfile
from zipfile import ZipFile, ZipInfo

ROOT = Path(__file__).resolve().parents[1]
MAINTAINER_FILES = {
    'mkdocs.yml', 'portal/index.md', 'portal/downloads.md', 'portal/mark.svg', 'portal/layers.svg',
    'portal/theme.css', 'tools/portal.py', 'tools/portal-requirements.txt',
    'tools/portal.md', 'tools/check_portal.py',
    '.github/workflows/check.yml', '.gitignore', 'tools/zig_bindings.py',
    'tools/release-files.txt', 'tools/release.py', 'tools/test_release.py',
}


def version(root):
    header = (root / 'include/kore/sdk.h').read_text(encoding='utf-8')
    parts = []
    for name in ('MAJOR', 'MINOR', 'PATCH'):
        values = re.findall(rf'^#define KORE_SDK_VERSION_{name} (.*)$', header, re.M)
        if len(values) != 1 or not re.fullmatch(r'0|[1-9][0-9]*', values[0]):
            raise ValueError(f'invalid SDK {name} component')
        parts.append(values[0])
    return '.'.join(parts)


def files(root, tracked=None):
    names = (root / 'tools/release-files.txt').read_text(encoding='utf-8').splitlines()
    if names != sorted(set(names)):
        raise ValueError('release list must be sorted and unique')
    required = {'LICENSE', 'README.md', 'SKILL.md', 'docs/spica.md',
                'examples/split/main.c', 'examples/split/probe.c', 'examples/split/probe.h',
                'examples/split/flags.rsp', 'examples/split/link.rsp', 'examples/split/tcc.rsp',
                'include/stdatomic.h', 'include/float.h', 'examples/atomic.c', 'CHANGELOG.md', 'include/kore/sdk.h',
                'LICENSE-MIT', 'docs/hosted-cpp.md', 'examples/native.cc',
                'docs/api.md', 'docs/cpp.md', 'docs/toolchain.md', 'examples/hello.cc',
                'bindings/zig/abi.zig', 'bindings/zig/kore.zig', 'bindings/zig/memory.zig',
                'include/kore/vio_accel.h', 'include/kore/vio_sound.h', 'include/kore/audio.h',
                'examples/vio-sound.c', 'docs/devices.md',
                'docs/zig.md', 'examples/sdk.zig', 'examples/sdk.rsp', 'examples/device-copy.zig',
                'tests/check_zig.py', 'tests/zig_memory.zig',
                'tests/check.py', 'tests/abi.c', 'tests/compute.c'}
    if not required.issubset(names):
        raise ValueError(f'missing required files: {sorted(required.difference(names))}')
    if tracked is not None:
        diff = (set(names) | MAINTAINER_FILES) ^ tracked
        if diff:
            raise ValueError(f'unreviewed or missing tracked paths: {sorted(diff)}')
    for name in names:
        if not re.fullmatch(r'LICENSE(?:-MIT)?|(?:README|SKILL|CHANGELOG)\.md|docs/[\w-]+\.md|'
                            r'examples/split/(?:main\.c|probe\.[ch]|(?:flags|link|tcc)\.rsp)|'
                            r'bindings/zig/(?:abi|kore|memory)\.zig|examples/sdk\.(?:zig|rsp)|'
                            r'examples/device-copy\.zig|tests/(?:check_zig\.py|zig_memory\.zig)|'
                            r'examples/[\w-]+\.cc?|include/(?:\w+/)*\w+\.h|'
                            r'tests/(?:check\.py|abi\.c|compute\.c)', name, re.ASCII):
            raise ValueError(f'unexpected distribution path: {name}')
        path = root
        for component in name.split('/'):
            path = path / component
            if path.is_symlink():
                raise ValueError(f'symlink in distribution: {name}')
        if not path.is_file():
            raise ValueError(f'missing distribution file: {name}')
    return names


def package(root, output, tag=None, tracked=None):
    names = files(root, tracked)
    number = version(root)
    if tag is not None and tag != 'v' + number:
        raise ValueError(f'expected v{number}, got {tag!r}')
    changes = (root / 'CHANGELOG.md').read_text(encoding='utf-8')
    sections = re.split(r'^## (.+)$', changes, flags=re.M)
    if sections[1:2] != [number] or not sections[2].strip() or sections[1::2].count(number) != 1:
        raise ValueError(f'expected a unique first changelog entry for {number}')

    prefix = 'kore-devkit-' + number
    output.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output) as work:
        archive = Path(work) / (prefix + '.zip')
        # Stored entries and a fixed DOS timestamp avoid host, time and zlib differences.
        with ZipFile(archive, 'w') as bundle:
            for name in names:
                info = ZipInfo(f'{prefix}/{name}', (1980, 1, 1, 0, 0, 0))
                info.create_system = 3
                info.external_attr = (stat.S_IFREG | 0o644) << 16
                bundle.writestr(info, (root / name).read_bytes())
        with ZipFile(archive) as bundle:
            bundle.extractall(work)
        kit = Path(work) / prefix
        subprocess.run([sys.executable, 'tests/check.py'], cwd=kit, check=True)
        digest = hashlib.sha256(archive.read_bytes()).hexdigest()
        checksum = archive.with_suffix('.zip.sha256')
        checksum.write_bytes(f'{digest}  {archive.name}\n'.encode('ascii'))
        notes = Path(work) / 'notes.md'
        notes.write_text(sections[2].strip() + '\n', encoding='utf-8')
        for item in (archive, checksum, notes):
            item.replace(output / item.name)
    return output / archive.name


def clean_tree(root):
    subprocess.run(['git', 'diff', '--exit-code', '--quiet', 'HEAD', '--'], cwd=root, check=True)
    return set(subprocess.check_output(
        ['git', 'ls-files', '-z'], cwd=root).decode().split('\0')[:-1])


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--tag', help='require this exact vMAJOR.MINOR.PATCH tag')
    parser.add_argument('--check-tree', action='store_true',
                        help='also require a clean, fully classified Git checkout')
    parser.add_argument('--output', type=Path, default=ROOT / 'dist')
    args = parser.parse_args()
    tracked = clean_tree(ROOT) if args.check_tree else None
    try:
        print(package(ROOT, args.output, args.tag, tracked))
    except ValueError as exc:
        parser.error(str(exc))


if __name__ == '__main__':
    main()
