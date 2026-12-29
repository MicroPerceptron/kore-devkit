# Kore Devkit changes

## 0.1.0

Initial public source kit for Kore core ABI 2.

- Build C and C++ applications against the public headers, including
  desktop services, file and process APIs, dynamic libraries and inference.
- Use the Zig 0.16.0 bindings for the C ABI, worker dispatch and device memory.
- Explore GPU, NPU, Accel, VIO accelerator and sound APIs through examples.
- Build multi-file C projects with `zig cc` and LLD, or use the TCC fallback in the Spica guide.
- Check declarations, layouts and examples on x86-64, AArch64 and RV64GC.
