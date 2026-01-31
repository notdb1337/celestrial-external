#pragma once
#include <entry/std/std.h>
#include <entry/device/dispatch/request/request.h>

namespace mouse {
	inline std::structs::mouse_object mouse_object = { };

	bool setup( std::structs::mouse_object* current_mouse_object );
	std::enums::ntstatus mouse_input( device::dispatch::request::request_dispatch* request );
}