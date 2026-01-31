#pragma once
#include <entry/std/std.h>
#include <entry/device/dispatch/dispatch.h>

namespace device {
	inline std::structs::unicode_string device_string = { };
	inline std::structs::unicode_string dos_string = { };

	inline std::structs::device_object* device_object = nullptr;

	inline void unload( std::structs::driver_object* driver_object ) {
		std::exports::io_delete_symbolic_link( &device::dos_string );
		if ( device::device_object )
			std::exports::io_delete_device( device::device_object );
	}

	bool setup( );
	std::enums::ntstatus entry_point( std::structs::driver_object* driver_object, std::structs::unicode_string* registry_path );
}