#pragma once
#include <entry/std/std.h>

namespace std::enums {
    enum ntstatus : std::int32_t {
        status_success = 0x00000000,
        status_unsuccessful = 0xC0000001
    };

    enum irp_major : std::int32_t {
        irp_mj_create = 0x00,
        irp_mj_close = 0x02,
        irp_mj_device_control = 0x0e,
        irp_mj_cleanup = 0x12,
        irp_mj_maximum_function = 0x1b
    };

    enum device_type : std::int32_t {
        file_device_unknown = 0x00000022,
        file_device_network = 0x00000012,
        file_device_secure_open = 0x00000100
    };

    enum object_attributes : std::uint32_t {
        obj_kernel_handle = 0x200,
        obj_case_insensitive = 0x40,
        obj_permanent = 0x10
    };

    enum io_allocation_action {
        keep_object = 1,
        deallocate_object = 2,
        deallocate_object_keep_registers = 3
    };

    enum kprocessor_mode : std::uint8_t {
        user_mode = 0,
        kernel_mode = 1
    };

    enum device_object_flags : std::uint32_t {
        do_device_initializing = 0x00000080,
        do_exclusive = 0x00000002,
        do_buffered_io = 0x00000004
    };

    enum io_type : std::uint32_t {
        io_type_device = 0x2
    };

    enum generic_access : std::uint32_t {
        generic_all = 0x10000000
    };

    enum pool_type {
        non_paged_pool = 0,
        non_paged_pool_execute = non_paged_pool,
        paged_pool,
        non_paged_pool_must_succeed = non_paged_pool + 2,
        dont_use_this_type,
        non_paged_pool_cache_aligned = non_paged_pool + 4,
        paged_pool_cache_aligned,
        non_paged_pool_cache_aligned_must_s = non_paged_pool + 6,
        max_pool_type,
        non_paged_pool_base = 0,
        non_paged_pool_base_must_succeed = non_paged_pool_base + 2,
        non_paged_pool_base_cache_aligned = non_paged_pool_base + 4,
        non_paged_pool_base_cache_aligned_must_s = non_paged_pool_base + 6,
        non_paged_pool_session = 32,
        paged_pool_session = non_paged_pool_session + 1,
        non_paged_pool_must_succeed_session = paged_pool_session + 1,
        dont_use_this_type_session = non_paged_pool_must_succeed_session + 1,
        non_paged_pool_cache_aligned_session = dont_use_this_type_session + 1,
        paged_pool_cache_aligned_session = non_paged_pool_cache_aligned_session + 1,
        non_paged_pool_cache_aligned_must_s_session = paged_pool_cache_aligned_session + 1,
        non_paged_pool_nx = 512,
        non_paged_pool_nx_cache_aligned = non_paged_pool_nx + 4,
        non_paged_pool_session_nx = non_paged_pool_nx + 32,
    };

    enum irp_level : std::uint8_t {
        dispatch_level = 2
    };

    enum pool_flags : std::uint8_t {
        pool_flag_non_paged = 0x40UI64
    };

    enum ldr_dll_load_reason : std::int32_t {
        load_reason_static_dependency = 0,
        load_reason_static_forwarder_dependency = 1,
        load_reason_dynamic_forwarder_dependency = 2,
        load_reason_delayload_dependency = 3,
        load_reason_dynamic_load = 4,
        load_reason_as_image_load = 5,
        load_reason_as_data_load = 6,
        load_reason_enclave_primary = 7,
        load_reason_enclave_dependency = 8,
        load_reason_unknown = -1
    };
}