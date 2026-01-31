#include <entry/std/std.h>
#include <entry/device/device.h>
#include <entry/process/memory/pages/pages.h>
#include <entry/mouse/mouse.h>

std::enums::ntstatus entry( std::structs::driver_object* driver_object, std::structs::unicode_string* registry_path ) {
	driver_object->driver_unload = &device::unload;

	if ( !resolver::setup( ) )
		return std::enums::ntstatus::status_unsuccessful;

	if ( !std::exports::setup( ) )
		return std::enums::ntstatus::status_unsuccessful;

	if ( !device::setup( ) )
		return std::enums::ntstatus::status_unsuccessful;

	if ( !mouse::setup( &mouse::mouse_object ) )
		return std::enums::ntstatus::status_unsuccessful;

	/*if ( !window::setup( ) )
		return std::enums::ntstatus::status_unsuccessful;*/

	return std::exports::io_create_driver( &device::entry_point );
}