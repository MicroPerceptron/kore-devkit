# Maintain the Kore developer portal

Use a clean checkout with Python 3.12 or 3.13 and Clang. Run these
commands from the repository root.

```sh
python3 -m venv .venv
. .venv/bin/activate
python -m pip install --only-binary=:all: -r tools/portal-requirements.txt
python tools/release.py
python -m mkdocs build --strict
python tools/check_portal.py
python -m http.server 8000 --bind 127.0.0.1 --directory site
```

Open <http://127.0.0.1:8000/>. Try searching for `kore_spmd_dispatch`,
follow the header link, and check both downloads. Extract the documentation
ZIP and serve its root the same way to try local search without internet.

## What to edit

- Edit guides in `docs/` and the first program in `README.md`. Keep links
  relative so the Markdown works in the source kit. Rerun the release
  command after changing a packaged file. The build rejects a stale ZIP.
- Edit the landing page, downloads and artwork in `portal/`. Register new
  portal-only paths in `MAINTAINER_FILES` in `tools/release.py`. The source
  ZIP stays independent of MkDocs.
- Update navigation in `mkdocs.yml`. The hook in `tools/portal.py` takes
  the SDK version and ABI from the headers and renders public source files.
  Test both color schemes and the narrow navigation drawer. Keep fonts,
  scripts, styles and search data local.
- Refresh the pinned Python environment in isolation. Check the installed
  Material license path, link checks and search after upgrades. Material
  9.8.3 announces the end of support for May 5, 2027. Review the theme
  and build dependencies before then.

## Publishing

The Devkit workflow builds the Pages artifact on pull requests. Only
`main` deploys after all SDK and portal checks pass. The repository uses
the GitHub Actions publishing source and the `github-pages` environment
allows the `main` branch. To redeploy, run the workflow on `main`.

The site tracks the current SDK snapshot. The source checksum identifies
a particular build, even if several commits share an SDK version.
The site does not publish a GitHub Release or include a compiler.
