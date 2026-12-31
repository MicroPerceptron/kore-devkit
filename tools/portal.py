# SPDX-License-Identifier: MPL-2.0
"""MkDocs hooks. Publish only the reviewed kit and the portal's own assets."""
import hashlib
from importlib.metadata import distribution
from pathlib import Path
import re
from zipfile import ZIP_DEFLATED, ZipFile

from mkdocs.exceptions import PluginError
from mkdocs.plugins import event_priority
from mkdocs.structure.files import File

from tools import release


def on_files(files, *, config):
    for file in files:
        if file.src_dir != config.docs_dir:
            continue
        if ('portal/' + file.src_uri not in release.MAINTAINER_FILES
                or Path(file.abs_src_path).is_symlink()):
            raise PluginError(f'Unreviewed portal asset: {file.src_uri}')

    root = release.ROOT
    version = release.version(root)
    header = (root / 'include/kore.h').read_text()
    abi = re.search(r'^#define KORE_ABI_VERSION (\d+)$', header, re.M)[1]
    config.extra.update(sdk=version, abi=abi)
    archive = root / 'dist' / f'kore-devkit-{version}.zip'
    checksum = archive.with_suffix('.zip.sha256')
    rebuild = 'Rebuild the matching source ZIP with python tools/release.py'
    if not archive.is_file() or not checksum.is_file():
        raise PluginError(rebuild)
    digest = hashlib.sha256(archive.read_bytes()).hexdigest()
    if checksum.read_text() != f'{digest}  {archive.name}\n':
        raise PluginError(rebuild)

    def add(name, data):
        files.append(File.generated(config, name, content=data))

    add('downloads/' + archive.name, archive.read_bytes())
    add('downloads/' + checksum.name, checksum.read_bytes())
    material = distribution('mkdocs-material')
    notice = next(p for p in material.files if str(p).endswith('.dist-info/licenses/LICENSE'))
    add('material-license.txt', notice.read_text())

    names = release.files(root)
    with ZipFile(archive) as kit:
        if kit.namelist() != [f'{archive.stem}/{name}' for name in names]:
            raise PluginError(rebuild)
        for name in names:
            data = kit.read(f'{archive.stem}/{name}')
            if data != (root / name).read_bytes():
                raise PluginError(f'{name} changed. {rebuild}')
            if name == 'SKILL.md':
                # Preserve the exact installable file instead of rendering its front matter.
                skill = File.generated(config, 'SKILL.txt', content=data)
                skill.dest_uri = name
                files.append(skill)
            elif name == 'README.md':
                add('start.md', data)
            elif name == 'tests/check.py' or name.endswith('.md') or name.startswith('LICENSE'):
                add(name, data)
            elif name.startswith(('include/', 'examples/', 'bindings/')):
                lang = {'.cc': 'cpp', '.zig': 'zig', '.rsp': 'text'}.get(Path(name).suffix, 'c')
                add('source/' + name, data)
                # Keep large generated declarations out of the in-browser search index.
                meta = '---\nsearch:\n  exclude: true\n---\n' if name.startswith('bindings/') else ''
                link = '../' * name.count('/') + 'source/' + name
                add(name + '.md', f'{meta}# `{name}`\n\n[Raw source]({link})\n\n'
                    f'~~~{lang}\n{data.decode()}\n~~~\n')


def on_page_markdown(markdown, *, page, config, files):
    if page.file.src_uri.startswith(('examples/', 'include/', 'bindings/')):
        return markdown
    markdown = markdown.replace('@VERSION@', config.extra["sdk"]).replace('@ABI@', config.extra["abi"])
    if page.file.src_uri == 'start.md':
        markdown = markdown.replace('[portal]: https://microperceptron.github.io/kore-devkit/',
                                    '[portal]: index.md')
    markdown = markdown.replace('](../README.md)', '](../start.md)').replace('SKILL.md)', 'SKILL.txt)')
    return re.sub(r'\]\(((?:\.\./)?(?:include|examples|bindings)/[^)]+)\)', r'](\1.md)', markdown)


@event_priority(-100)
def on_post_build(*, config):
    # Package after Material writes the search index. Skip the archive itself.
    site = Path(config.site_dir)
    if not (site / 'search/search_index.json').is_file():
        raise PluginError('Missing offline search index')
    target = site / 'downloads' / f'kore-devkit-docs-{config.extra["sdk"]}.zip'
    with ZipFile(target, 'w', ZIP_DEFLATED) as bundle:
        for path in sorted(site.rglob('*')):
            if path.is_symlink():
                raise PluginError(f'Unexpected symlink in generated site: {path}')
            if any(part.startswith('.') for part in path.relative_to(site).parts):
                continue
            if path == target or not path.is_file():
                continue
            name = path.relative_to(site).as_posix()
            if name == 'downloads/index.html':
                # A downloaded copy cannot contain a second copy of itself.
                html = path.read_text().replace(f'href="{target.name}"',
                                                f'href="{config.site_url}downloads/{target.name}"')
                bundle.writestr(name, html)
            else:
                bundle.write(path, name)
