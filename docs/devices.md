# Device interfaces

[Program API](../include/kore/program.h) · [Virtual accelerator](../include/kore/vio_accel.h) · [Virtual sound](../include/kore/vio_sound.h) · [Audio endpoints](../include/kore/audio.h) · [PCI names](../include/kore/pci_names.h)

## PCI display names

Link with `-lpci_names`. Pass a writable length pointer. A match returns a
borrowed UTF-8 span for the library's lifetime. Print it with `fwrite` using
the returned byte count. A missing name yields null and zero length. Looking
up an ID conveys no access to the device.

## Virtual I/O (VIO)

A launch with `virtual-device` can open one model at a time. Use
`openat(KORE_AT_HELD, name, O_RDWR)` with [fcntl.h](../include/fcntl.h)
and [kore/program.h](../include/kore/program.h).

| Name | Register device ID | Command layout |
| --- | --- | --- |
| `device/virtual/accel` | `KORE_VIO_ID_ACCEL` | [Virtual accelerator](../include/kore/vio_accel.h) |
| `device/virtual/sound` | `KORE_VIO_ID_SOUND` | [Virtual sound](../include/kore/vio_sound.h) |

The VIO rename preserves the register layout, magic and accelerator path.
Update older source to include `<kore/vio_accel.h>` and use
`KoreVioRegisters` and `KORE_VIO_*`. Accelerator opcodes still use
`KORE_ACCEL_*`.

- Map the register page at `KORE_VIO_MAP_REGISTERS`. Use a volatile
  `KoreVioRegisters` view and check magic, version and device ID. In reset,
  map the memory to lend at `KORE_VIO_MAP_MEMORY`. Device addresses are
  offsets within this region. Check bounds and alignment before publication.
- Follow the status sequence in the register declaration. Negotiate features,
  lay out the split queue and observe device acknowledgement. Publish queue
  writes before ringing with one 32-bit write. Read one 32-bit interrupt
  count after readiness. Volatile register accesses alone do not
  synchronize shared memory.
- Publish the available index with release ordering and load the used
  index with acquire ordering before reading completions. Check the chain
  ID, byte count and status before using the little-endian response.
- Close the descriptor before unmapping the loan. See [descriptors](posix.md)
  for mapping and poll semantics.

### Accelerator

Create a context, operand and result buffers, a queue and a program.
Submit the bindings. Leave the buffers alone until the event completes
and is destroyed. Read results, then release the remaining objects.
Reset invalidates prior object IDs.

### Sound

The [loopback example](../examples/vio-sound.c) drives one split queue
directly. From the SDK root with a matching [Zig driver](toolchain.md) installed, run

```sh
+heap zig cc -O2 -Iinclude examples/vio-sound.c -o loopback
sys::exec.ctl install loopback
loopback
```

Expect `VIO sound loopback passed`. The virtual input captures the output
without using a microphone or speaker. Each frame contains left and right
signed 16-bit little-endian samples at 48 kHz. Start both streams, ask for
their positions and transfer whole frames. Each stream counts frames from
its own start. An input read can return fewer frames than requested while
the output is running. Advance by the actual `frames` count.

### Audio service endpoints

A backend can also share a ring with the mixer using
[the endpoint API](../include/kore/audio.h). Size the window with
`kore_audio_endpoint_bytes`, format it in the device loan, publish its clock
and attach it. Only a launch with the audio backend capability can attach.
Consume each command once and notify the service when it completes.
Withdraw the endpoint and close its handle before releasing its memory.
The loopback example needs only the VIO device.

## NPU

Use `kore_npu_query` from main to check the granted device and its limits.
Allocate a single shared tensor arena, then provide the program and bindings
outside that arena. Validate each offset and size against the allocation.
Match access modes to port order and zero reserved fields. Follow the format
and alignment requirements in `kore_npu_run`.

Keep CPU access out of the arena during execution. Only consume outputs on
success. On ordinary completion free the idle arena by base pointer.
On `KORE_NPU_STATUS_QUARANTINED`, abandon the arena. Read diagnostics with
`kore_npu_last_error` into separate storage.

## GPU and shared accelerator memory

[Discovery and storage](../include/kore/accel.h) · [GPU](../include/kore/gpu.h) · [NPU](../include/kore/npu.h)

Zig programs can use [named GPU and NPU allocators](zig.md) over this arena.

Call from main. A launch may carry a GPU (`gpu`), an NPU (`accelerator`),
both or neither. Arena allocation needs the memory grant (`engine-memory`)
and a working heap. These grants come from the launcher. Device discovery
does not request additional privileges. A virtual device descriptor cannot
be passed to these calls.

```sh
+heap zig cc -O2 -Iinclude examples/accelerators.c -o devices
sys::exec.ctl install devices
devices
```

[accelerators.c](../examples/accelerators.c) queries each device
independently. Inspect the returned limits only after `KORE_ACCEL_OK`.
A zero `ring_abi` means this execution path is unavailable. A nonzero
value still leaves package and geometry acceptance to the provider.

| Call | Contract |
| --- | --- |
| `kore_accel_alloc` | Allocate one shared CPU mapping. Pass the original base to each run. The GPU and NPU can use the same bytes in sequence. |
| `kore_gpu_run` | Supply a compatible Xe or AMD native package and a nonzero nanosecond execution budget. Zero both geometry arrays for package defaults, or supply three positive group counts and three positive local dimensions. |
| `kore_npu_run` | Supply a VPUX ELF or a 16-byte XDNA selector. XDNA uses three disjoint page-aligned ranges in read, read, write order. Allow room for page rounding. |
| `kore_accel_last_error` | Copy the last host diagnostic into separate storage before another operation replaces it. Local argument refusals may leave the previous text. |
| `kore_accel_free` | Release an idle arena by exact base address. Invalidates every pointer into the arena on success. |

Each `KoreAccelBinding` describes an offset, nonzero byte count, access
mode and a zero reserved word. Array index selects the package slot. An
arena is the unit of sharing. Keep unrelated sensitive data outside it.
Keep descriptors and package storage outside the arena and immutable for
the whole call. Never touch the arena from any thread while a device runs.
Check that the page-rounded span fits the device before import.

On success the device has retired its work. Only then consume output.
On an ordinary failure discard output and free the idle arena. A timeout
does not prove that no work ran. Never replay automatically.
**On `KORE_ACCEL_QUARANTINED`, abandon the entire arena.** No reads,
writes, reuse or free. This also applies to the other device.

[device-copy.c](../examples/device-copy.c) loads a package through the
filesystem session, runs it and checks the bytes. Supply your own trusted
package that copies 4096 bytes from slot 0 to slot 1 with package-defined
geometry. Run the installed example with `xe`, `amd` or `vpux` followed
by the package path. This SDK distributes no device code or compiler.
