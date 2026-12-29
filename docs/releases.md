# SDK releases

The SDK version identifies the headers, Zig bindings, examples and guides.
It advances independently of the operating system. To print the version of
the headers selected by the compiler, use

```c
#include <kore/sdk.h>
#include <stdio.h>

int main(void) {
    puts(KORE_SDK_VERSION_STRING);
    return 0;
}
```

[The SDK header](../include/kore/sdk.h) defines the three numeric components.
Compare them as integers in major, minor, patch order. For example, a program
that expects the first minor series can check

```c
#if KORE_SDK_VERSION_MAJOR != 0 || KORE_SDK_VERSION_MINOR != 1
#error "This program targets the 0.1 series of the Kore SDK"
#endif
```

## Compatibility

| Question | Check |
| --- | --- |
| Which source interfaces can I compile against? | SDK version and [changes](../CHANGELOG.md) |
| Which core layouts does my program use? | `KORE_ABI_VERSION` from [kore.h](../include/kore.h) |
| Can the installed runtime link the calls I need? | [Availability](availability.md) and the export checks in [the guide](../README.md) |
| Can this launch use a service or device? | Its grants, device support and the status returned by the call |

The initial 0.1 series targets core ABI 2 on little-endian LP64 systems.
A version number never grants access or promises a particular model, device
or optional library. Rebuild and retest when a layout or contract changes.

## Version policy

Each release has a unique `MAJOR.MINOR.PATCH` version and matching
`vMAJOR.MINOR.PATCH` tag. Published versions are immutable. A correction
gets a new version.

- Patch releases preserve source and ABI compatibility. They can correct
  documentation, examples and checks.
- Before 1.0, a minor release can add or change interfaces. The changelog
  records breaks and migration steps. Pin the minor series when building
  against a 0.x SDK.
- From 1.0, minor releases add compatible interfaces. Breaking changes to
  declarations, layouts or documented behavior require a new major version.

## Build the source archive

Use the [host prerequisites](../README.md). In a clean Git checkout,
verify the generated bindings and build the kit with

```sh
python3 tools/zig_bindings.py --check
python3 tools/release.py --check-tree
cd dist
shasum -a 256 -c kore-devkit-0.1.0.zip.sha256
unzip kore-devkit-0.1.0.zip
cd kore-devkit-0.1.0
python3 tests/check.py
python3 tests/check_zig.py
```

Use the filenames for the version in your checkout. The packaging tool uses
an explicit list of source files and verifies the extracted kit.
It also produces a SHA-256 checksum and the current changelog entry.
Check the digest against a trusted copy before using an archive.

The ZIP includes headers, bindings, examples, guides, the Spica skill
and standalone checks.
For use on Kore, transfer the extracted folder and follow the first
program in the README. The [compiler](toolchain.md) and runtime come
from your Kore installation or a separate toolchain.
