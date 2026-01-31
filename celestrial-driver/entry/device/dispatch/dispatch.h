#pragma once
#include <entry/std/std.h>
#include <entry/process/process.h>
#include <entry/device/dispatch/request/request.h>
#include <entry/mouse/mouse.h>

namespace device::dispatch {
	std::enums::ntstatus dispatch_handler( std::structs::device_object* device_object, std::structs::irp* irp );
}