/* SPDX-License-Identifier: MPL-2.0 */
#ifndef KORE_VIO_ACCEL_H
#define KORE_VIO_ACCEL_H

/* Little-endian virtual accelerator wire format. See docs/devices.md. */
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
#define KORE_WIRE_ASSERT static_assert
#else
#define KORE_WIRE_ASSERT _Static_assert
#endif

#define KORE_ACCEL_PROTOCOL_MAJOR 1
#define KORE_ACCEL_PROTOCOL_MINOR 0
#define KORE_ACCEL_DEVICE_ID 0x6c636361u

#define KORE_ACCEL_OP_GET_DEVICE_INFO 0x0001
#define KORE_ACCEL_OP_CREATE_CONTEXT 0x0100
#define KORE_ACCEL_OP_DESTROY_CONTEXT 0x0101
#define KORE_ACCEL_OP_ALLOCATE_BUFFER 0x0200
#define KORE_ACCEL_OP_FREE_BUFFER 0x0201
#define KORE_ACCEL_OP_WRITE_BUFFER 0x0202
#define KORE_ACCEL_OP_READ_BUFFER 0x0203
#define KORE_ACCEL_OP_LOAD_PROGRAM 0x0300
#define KORE_ACCEL_OP_UNLOAD_PROGRAM 0x0301
#define KORE_ACCEL_OP_CREATE_QUEUE 0x0400
#define KORE_ACCEL_OP_DESTROY_QUEUE 0x0401
#define KORE_ACCEL_OP_SUBMIT 0x0500
#define KORE_ACCEL_OP_POLL_EVENT 0x0501
#define KORE_ACCEL_OP_CANCEL_EVENT 0x0502
#define KORE_ACCEL_OP_DESTROY_EVENT 0x0503

#define KORE_ACCEL_STATUS_OK 0
#define KORE_ACCEL_STATUS_UNSUPPORTED 1
#define KORE_ACCEL_STATUS_INCOMPATIBLE 2
#define KORE_ACCEL_STATUS_INVALID_ARGUMENT 3
#define KORE_ACCEL_STATUS_OUT_OF_BOUNDS 4
#define KORE_ACCEL_STATUS_BUSY 5
#define KORE_ACCEL_STATUS_OUT_OF_MEMORY 6
#define KORE_ACCEL_STATUS_RESOURCE_LIMIT 7
#define KORE_ACCEL_STATUS_DEADLINE_EXPIRED 8
#define KORE_ACCEL_STATUS_DEVICE_LOST 9
#define KORE_ACCEL_STATUS_PERMISSION_DENIED 10
#define KORE_ACCEL_STATUS_STALE_OBJECT 11
#define KORE_ACCEL_STATUS_INTERNAL_ERROR 0xffff

#define KORE_ACCEL_EVENT_PENDING 0
#define KORE_ACCEL_EVENT_COMPLETE 1
#define KORE_ACCEL_EVENT_FAILED 2
#define KORE_ACCEL_EVENT_CANCELLED 3

#define KORE_ACCEL_BUFFER_TRANSFER_SOURCE 0x1u
#define KORE_ACCEL_BUFFER_TRANSFER_DESTINATION 0x2u
#define KORE_ACCEL_BUFFER_PROGRAM_INPUT 0x4u
#define KORE_ACCEL_BUFFER_PROGRAM_OUTPUT 0x8u
#define KORE_ACCEL_BUFFER_MUTABLE_STATE 0x10u
#define KORE_ACCEL_MEMORY_HOST 1
#define KORE_ACCEL_ACCESS_READ 1
#define KORE_ACCEL_ACCESS_WRITE 2
#define KORE_ACCEL_ACCESS_READ_WRITE 3

#define KORE_ACCEL_PROGRAM_FORMAT 0x4d50534bu
#define KORE_ACCEL_PROGRAM_IDENTITY 0x4d50534bu
#define KORE_ACCEL_PROGRAM_ARTIFACT_BYTES 8
#define KORE_ACCEL_PROGRAM_ARTIFACT { 0x4b, 0x53, 0x50, 0x4d, 0x01, 0x00, 0x00, 0x00 }
#define KORE_ACCEL_PROGRAM_RESIDENT_BYTES 64

#define KORE_ACCEL_KERNEL_SIN 0x0100u
#define KORE_ACCEL_KERNEL_COS 0x0101u
#define KORE_ACCEL_KERNEL_TAN 0x0102u
#define KORE_ACCEL_KERNEL_EXP 0x0103u
#define KORE_ACCEL_KERNEL_LOG 0x0104u
#define KORE_ACCEL_KERNEL_SQRT 0x0105u

struct kore_accel_config {
    uint16_t protocol_major;
    uint16_t protocol_minor;
    uint16_t command_queue_count;
    uint16_t max_chain_descriptors;
    uint32_t max_request_bytes;
    uint32_t max_response_bytes;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_config) == 16, "config");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_config, protocol_major) == 0, "config.protocol_major");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_config, protocol_minor) == 2, "config.protocol_minor");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_config, command_queue_count) == 4, "config.command_queue_count");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_config, max_chain_descriptors) == 6, "config.max_chain_descriptors");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_config, max_request_bytes) == 8, "config.max_request_bytes");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_config, max_response_bytes) == 12, "config.max_response_bytes");

struct kore_accel_request {
    uint16_t opcode;
    uint16_t flags;
    uint32_t payload_bytes;
    uint64_t request_id;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_request) == 16, "request");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_request, opcode) == 0, "request.opcode");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_request, flags) == 2, "request.flags");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_request, payload_bytes) == 4, "request.payload_bytes");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_request, request_id) == 8, "request.request_id");

struct kore_accel_response {
    uint16_t status;
    uint16_t flags;
    uint32_t payload_bytes;
    uint64_t request_id;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_response) == 16, "response");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_response, status) == 0, "response.status");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_response, flags) == 2, "response.flags");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_response, payload_bytes) == 4, "response.payload_bytes");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_response, request_id) == 8, "response.request_id");

struct kore_accel_device_info {
    uint8_t uuid[16];
#ifdef __cplusplus
    uint16_t device_class;
#else
    uint16_t class;
#endif
    uint16_t reserved;
    uint32_t vendor_id;
    uint32_t device_id;
    uint64_t capabilities;
    uint32_t max_contexts;
    uint32_t max_buffers_per_context;
    uint32_t max_programs_per_context;
    uint32_t max_queues_per_context;
    uint32_t max_events_per_context;
    uint32_t max_bindings_per_submission;
    uint64_t max_buffer_bytes;
    uint64_t max_artifact_bytes;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_device_info) == 76, "device_info");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, uuid) == 0, "device_info.uuid");
#ifdef __cplusplus
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, device_class) == 16, "device_info.class");
#else
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, class) == 16, "device_info.class");
#endif
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, reserved) == 18, "device_info.reserved");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, vendor_id) == 20, "device_info.vendor_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, device_id) == 24, "device_info.device_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, capabilities) == 28, "device_info.capabilities");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, max_contexts) == 36, "device_info.max_contexts");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, max_buffers_per_context) == 40, "device_info.max_buffers_per_context");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, max_programs_per_context) == 44, "device_info.max_programs_per_context");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, max_queues_per_context) == 48, "device_info.max_queues_per_context");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, max_events_per_context) == 52, "device_info.max_events_per_context");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, max_bindings_per_submission) == 56, "device_info.max_bindings_per_submission");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, max_buffer_bytes) == 60, "device_info.max_buffer_bytes");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_device_info, max_artifact_bytes) == 68, "device_info.max_artifact_bytes");

struct kore_accel_create_context {
    uint32_t flags;
    uint32_t reserved;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_create_context) == 8, "create_context");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_create_context, flags) == 0, "create_context.flags");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_create_context, reserved) == 4, "create_context.reserved");

struct kore_accel_object {
    uint64_t object_id;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_object) == 8, "object");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_object, object_id) == 0, "object.object_id");

struct kore_accel_allocate_buffer {
    uint64_t context_id;
    uint64_t bytes;
    uint64_t alignment;
    uint8_t memory_domain;
    uint8_t reserved0[7];
    uint32_t usage;
    uint32_t reserved1;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_allocate_buffer) == 40, "allocate_buffer");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_allocate_buffer, context_id) == 0, "allocate_buffer.context_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_allocate_buffer, bytes) == 8, "allocate_buffer.bytes");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_allocate_buffer, alignment) == 16, "allocate_buffer.alignment");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_allocate_buffer, memory_domain) == 24, "allocate_buffer.memory_domain");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_allocate_buffer, reserved0) == 25, "allocate_buffer.reserved0");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_allocate_buffer, usage) == 32, "allocate_buffer.usage");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_allocate_buffer, reserved1) == 36, "allocate_buffer.reserved1");

struct kore_accel_transfer_buffer {
    uint64_t buffer_id;
    uint64_t offset;
    uint64_t bytes;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_transfer_buffer) == 24, "transfer_buffer");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_transfer_buffer, buffer_id) == 0, "transfer_buffer.buffer_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_transfer_buffer, offset) == 8, "transfer_buffer.offset");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_transfer_buffer, bytes) == 16, "transfer_buffer.bytes");

struct kore_accel_load_program {
    uint64_t context_id;
    uint32_t format;
    uint32_t flags;
    uint32_t target[12];
    uint64_t payload_bytes;
    uint64_t resident_bytes;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_load_program) == 80, "load_program");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_load_program, context_id) == 0, "load_program.context_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_load_program, format) == 8, "load_program.format");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_load_program, flags) == 12, "load_program.flags");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_load_program, target) == 16, "load_program.target");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_load_program, payload_bytes) == 64, "load_program.payload_bytes");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_load_program, resident_bytes) == 72, "load_program.resident_bytes");

struct kore_accel_create_queue {
    uint64_t context_id;
    uint32_t flags;
    uint32_t reserved;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_create_queue) == 16, "create_queue");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_create_queue, context_id) == 0, "create_queue.context_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_create_queue, flags) == 8, "create_queue.flags");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_create_queue, reserved) == 12, "create_queue.reserved");

struct kore_accel_submit {
    uint64_t queue_id;
    uint64_t program_id;
    uint32_t binding_count;
    uint32_t flags;
    uint64_t timeout_ns;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_submit) == 32, "submit");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_submit, queue_id) == 0, "submit.queue_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_submit, program_id) == 8, "submit.program_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_submit, binding_count) == 16, "submit.binding_count");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_submit, flags) == 20, "submit.flags");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_submit, timeout_ns) == 24, "submit.timeout_ns");

struct kore_accel_binding {
    uint64_t buffer_id;
    uint64_t offset;
    uint64_t bytes;
    uint32_t slot;
    uint8_t access;
    uint8_t reserved[3];
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_binding) == 32, "binding");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_binding, buffer_id) == 0, "binding.buffer_id");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_binding, offset) == 8, "binding.offset");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_binding, bytes) == 16, "binding.bytes");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_binding, slot) == 24, "binding.slot");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_binding, access) == 28, "binding.access");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_binding, reserved) == 29, "binding.reserved");

struct kore_accel_submit_response {
    uint64_t event_id;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_submit_response) == 8, "submit_response");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_submit_response, event_id) == 0, "submit_response.event_id");

struct kore_accel_event_state {
    uint16_t state;
    uint16_t error;
    uint32_t reserved;
} __attribute__((packed));
KORE_WIRE_ASSERT(sizeof(struct kore_accel_event_state) == 8, "event_state");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_event_state, state) == 0, "event_state.state");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_event_state, error) == 2, "event_state.error");
KORE_WIRE_ASSERT(offsetof(struct kore_accel_event_state, reserved) == 4, "event_state.reserved");

#undef KORE_WIRE_ASSERT

#endif
