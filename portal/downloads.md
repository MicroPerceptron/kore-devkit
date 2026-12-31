# Download the devkit

**SDK @VERSION@ · Core ABI @ABI@**

These builds follow the public main branch. Save the checksum with your
copy to identify the exact snapshot. The [native compiler](docs/toolchain.md)
and runtime are supplied separately.

## Source kit

[Download source ZIP](downloads/kore-devkit-@VERSION@.zip){ .md-button .md-button--primary }
[SHA-256](downloads/kore-devkit-@VERSION@.zip.sha256)

The kit contains the headers, Zig bindings, examples, Markdown guides,
Spica skill and checks. Compare the checksum with a trusted copy before
extracting. Open the README or [build your first program](start.md).

## Offline portal

<a class="md-button" href="kore-devkit-docs-@VERSION@.zip">Download searchable documentation</a>

Extract the ZIP. From the extracted folder on a host with Python 3, run

```sh
python3 -m http.server 8000 --bind 127.0.0.1
```

Open <http://127.0.0.1:8000/> in a browser. Keep the server running for
search. The guides, source examples and search index are all local.
The GitHub links require a connection.

## Terms

Read the [MPL-2.0](LICENSE) for the headers, bindings, tests and tools,
the [MIT license](LICENSE-MIT) for the examples and guides, and the
[Material for MkDocs notice](material-license.txt) for the theme.
See [versioning](docs/releases.md) and the [changelog](CHANGELOG.md)
for compatibility.
