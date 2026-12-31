# SPDX-License-Identifier: MPL-2.0
"""Check the rendered project paths, local search and downloadable snapshot."""
from html.parser import HTMLParser
import json
from pathlib import Path
from urllib.parse import unquote, urljoin, urlsplit
from zipfile import ZipFile

from release import ROOT, version

SITE = ROOT / 'site'
PREFIX = '/kore-devkit/'


class Links(HTMLParser):
    def __init__(self):
        super().__init__()
        self.urls = set()
        self.ids = set()

    def handle_starttag(self, tag, attrs):
        for key, value in attrs:
            if key == 'id':
                self.ids.add(value)
            if key in ('href', 'src') and value:
                if (key == 'src' or tag == 'link' and ('rel', 'stylesheet') in attrs) and (
                        urlsplit(value).netloc or urlsplit(value).scheme):
                    raise ValueError(f'External asset: {value}')
                self.urls.add(value)


def check():
    pages = {}
    for path in SITE.rglob('*.html'):
        links = Links()
        links.feed(path.read_text(encoding='utf-8'))
        pages[path] = links
    index = (SITE / 'search/search_index.json').read_text(encoding='utf-8')
    docs = json.loads(index)['docs']
    if not any('kore_spmd_dispatch' in doc.get('text', '') for doc in docs):
        raise ValueError('Missing API search result')
    pages[SITE / 'index.html'].urls.update(doc['location'] for doc in docs)

    for path, links in pages.items():
        base = PREFIX + path.relative_to(SITE).as_posix()
        for url in links.urls:
            target = urlsplit(urljoin(base, url))
            if target.scheme or target.netloc:
                continue
            if not target.path.startswith(PREFIX):
                raise ValueError(f'{base}: link escapes project: {url}')
            dest = SITE / unquote(target.path[len(PREFIX):])
            if dest.is_dir():
                dest /= 'index.html'
            if not dest.is_file() or (target.fragment and dest in pages
                                      and unquote(target.fragment) not in pages[dest].ids):
                raise ValueError(f'{base}: broken link: {url}')

    number = version(ROOT)
    with ZipFile(SITE / 'downloads' / f'kore-devkit-docs-{number}.zip') as offline:
        for name in ['index.html', 'search/search_index.json', 'SKILL.md',
                     f'downloads/kore-devkit-{number}.zip', 'docs/api/index.html']:
            if offline.read(name) != (SITE / name).read_bytes():
                raise ValueError(f'Offline copy differs: {name}')
        if offline.read('SKILL.md') != (ROOT / 'SKILL.md').read_bytes():
            raise ValueError('Skill must be installable verbatim')
    print(f'Checked {len(pages)} pages, {len(docs)} search entries and offline SDK {number}')


if __name__ == '__main__':
    check()
