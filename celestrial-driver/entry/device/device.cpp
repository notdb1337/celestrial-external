#include <entry/device/device.h>

bool device::setup( ) {
	std::exports::rtl_init_unicode_string( &device_string, L"\\Device\\WinXos" );
	if ( !device_string.buffer )
		return false;

	std::exports::rtl_init_unicode_string( &dos_string, L"\\GLOBAL??\\WinXos" );
	if ( !dos_string.buffer )
		return false;
	return true;
}

std::enums::ntstatus device::entry_point( std::structs::driver_object* driver_object, std::structs::unicode_string* registry_path ) {
	auto status = std::exports::io_create_device( driver_object, 0, &device_string, std::enums::device_type::file_device_network, std::enums::device_type::file_device_secure_open, false, &device_object );
	if ( status || !device_object ) 
		return std::enums::ntstatus::status_unsuccessful;

	status = std::exports::io_create_symbolic_link( &dos_string, &device_string );
	if ( status ) {
		std::exports::io_delete_device( device_object );
		return std::enums::ntstatus::status_unsuccessful;
	}

	for ( auto i = 0; i < std::enums::irp_major::irp_mj_maximum_function; i++ )
		driver_object->major_function[ i ] = &device::dispatch::dispatch_handler;

	device_object->flags |= std::enums::device_object_flags::do_buffered_io;
	device_object->flags &= ~std::enums::device_object_flags::do_device_initializing;

	return std::enums::ntstatus::status_success;
}