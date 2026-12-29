# SPDX-License-Identifier: MPL-2.0
"""Distribution boundary and version tests. CI also compiles the real ZIP."""
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile
import unittest
from zipfile import ZipFile

import release


class Distribution(unittest.TestCase):
    def setUp(self):
        work = tempfile.TemporaryDirectory()
        self.addCleanup(work.cleanup)
        self.root = Path(work.name)
        self.output = self.root / 'dist'
        self.names = release.files(release.ROOT)
        for name in self.names + ['tools/release-files.txt']:
            path = self.root / name
            path.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(release.ROOT / name, path)
        self.number = release.version(self.root)
        self.tag = 'v' + self.number
        self.changes = self.root / 'CHANGELOG.md'
        self.check = self.root / 'tests/check.py'
        # Check the working directory without spawning a compiler for each fixture.
        self.check.write_text("from pathlib import Path\nassert Path('include/kore/sdk.h').is_file()\n")

    def test_reproducible_and_only_reviewed_files(self):
        (self.root / 'include/extra.h').write_text('unreviewed')
        first = release.package(self.root, self.output, self.tag)
        os.utime(self.changes, (1, 1))
        self.changes.chmod(0o755)
        second = release.package(self.root, self.root / 'other', self.tag)
        self.assertEqual(first.read_bytes(), second.read_bytes())
        digest = hashlib.sha256(first.read_bytes()).hexdigest()
        self.assertEqual(first.with_suffix('.zip.sha256').read_text(), f'{digest}  {first.name}\n')
        with ZipFile(first) as bundle:
            self.assertEqual(bundle.namelist(), [f'{first.stem}/{n}' for n in self.names])
            for n in self.names:
                self.assertEqual(bundle.read(f'{first.stem}/{n}'), (self.root / n).read_bytes())

    def test_unclassified_tracked_file(self):
        tracked = set(self.names) | release.MAINTAINER_FILES
        self.assertEqual(release.files(self.root, tracked), self.names)
        with self.assertRaisesRegex(ValueError, 'unreviewed'):
            release.files(self.root, tracked | {'private.h'})

    def test_symlinked_directory(self):
        folder = self.root / 'include'
        folder.rename(self.root / 'elsewhere')
        folder.symlink_to(self.root / 'elsewhere', target_is_directory=True)
        with self.assertRaisesRegex(ValueError, 'symlink'):
            release.files(self.root)

    def test_manifest(self):
        manifest = self.root / 'tools/release-files.txt'
        for extra in ['../outside', 'tools/release.py', 'include/internal.so', 'LICENSE',
                      'tools/build.py', 'runtime/src/start.cc', 'examples/payload.wasm']:
            with self.subTest(extra=extra), self.assertRaises(ValueError):
                manifest.write_text('\n'.join(sorted(self.names + [extra])))
                release.files(self.root)
        for omitted in ['LICENSE', 'SKILL.md', 'examples/split/probe.h', 'bindings/zig/memory.zig',
                        'examples/device-copy.zig', 'LICENSE-MIT', 'examples/native.cc']:
            with self.subTest(omitted=omitted), self.assertRaisesRegex(ValueError, 'required'):
                manifest.write_text('\n'.join(n for n in self.names if n != omitted))
                release.files(self.root)

    def test_version_mismatch(self):
        with self.assertRaisesRegex(ValueError, 'expected v'):
            release.package(self.root, self.output, self.tag + '-other')
        self.changes.write_text('## 9.9.9\n')
        with self.assertRaisesRegex(ValueError, 'changelog'):
            release.package(self.root, self.output)
        header = self.root / 'include/kore/sdk.h'
        header.write_text(header.read_text().replace('VERSION_MAJOR ', 'VERSION_MAJOR 00'))
        with self.assertRaisesRegex(ValueError, 'MAJOR'):
            release.version(self.root)

    def test_notes_only_contain_current_version(self):
        self.changes.write_text(f'## {self.number}\n\nCurrent.\n\n## Older\n\nPrevious.\n')
        release.package(self.root, self.output)
        self.assertEqual((self.output / 'notes.md').read_text(), 'Current.\n')

    def test_failed_package_check_leaves_no_assets(self):
        self.check.write_text('raise SystemExit(1)\n')
        with self.assertRaises(subprocess.CalledProcessError):
            release.package(self.root, self.output)
        self.assertEqual(list(self.output.iterdir()), [])
