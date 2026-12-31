---
title: Kore Devkit
hide: [navigation, toc, footer]
---

<div class="intro" markdown>

<div markdown>

[SDK @VERSION@ · CORE ABI @ABI@](docs/releases.md){ .version }

# Build on Kore

Write native apps in C, C++ or Zig. Start with a terminal program, then explore threads, accelerators and the resident model.

[Get started :material-arrow-right:](start.md){ .md-button .md-button--primary }
[:material-download: Download SDK](downloads.md){ .md-button }

</div>

![Three layers of a Kore chip](layers.svg)

</div>

## Explore the devkit

<div class="grid cards" markdown>

-   :material-console: **Native toolchain**

    Compile with `zig cc` or `zig c++` and link multiple files with LLD.

    [Set up your compiler :material-arrow-right:](docs/toolchain.md)

-   :material-code-braces: **API reference**

    Find C declarations, read the headers and check runtime support.

    [Browse the API :material-arrow-right:](docs/api.md)

-   :material-layers-outline: **Zig bindings**

    Import the Kore module and choose an allocator for device memory.

    [Build with Zig :material-arrow-right:](docs/zig.md)

-   :material-cpu-64-bit: **Parallel programming**

    Split work across CPU cores with SPMD dispatch and resident workers.

    [Run a reduction :material-arrow-right:](docs/compute.md)

-   :material-memory: **Devices and VIO**

    Query GPUs and NPUs, share buffers and stream audio.

    [Explore devices :material-arrow-right:](docs/devices.md)

-   :material-robot-outline: **Spica**

    Install the SDK skill and walk through a multi-file C project with Pip.

    [Use the skill :material-arrow-right:](docs/spica.md)

</div>
