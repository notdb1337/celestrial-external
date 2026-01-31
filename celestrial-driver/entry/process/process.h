#pragma once
#include <entry/std/std.h>
#include <entry/device/device.h>
#include <entry/device/dispatch/dispatch.h>
#include <entry/device/dispatch/request/request.h>
#include <entry/process/memory/memory.h>
#include <entry/process/memory/pages/pages.h>

namespace process {
	inline std::structs::eprocess* eprocess = nullptr;
	inline std::uint64_t base_address = 0;
	inline std::uint64_t directory_table_base = 0;

	std::enums::ntstatus attach( device::dispatch::request::request_dispatch* request );
	std::enums::ntstatus read( device::dispatch::request::request_dispatch* request );
}