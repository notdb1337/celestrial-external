#include <entry/std/exports/exports.h>

bool std::exports::setup( ) {
	io_driver_object_type = *( void** )( resolver::ntoskrnl_base_address + offsets::io_driver_object_type );
	if ( !io_driver_object_type )
		return false;

	ps_initial_system_process = *( void** )( resolver::ntoskrnl_base_address + offsets::ps_initial_system_process );
	if ( !ps_initial_system_process )
		return false;

	/*auto pattern = ntoskrnl::find_pattern(
		resolver::ntoskrnl_base_address,
		ntoskrnl::get_size( resolver::ntoskrnl_base_address ),
		encrypt( "\x48\x8B\x05\x00\x00\x00\x00" ),
		encrypt( "xxx????" )
	);

	if ( !pattern )
		return false;

	auto rip_offset = *reinterpret_cast< std::int32_t* >( pattern + 3 );
	ps_loaded_module_list = *( void** )( pattern + 7 + rip_offset );
	if ( !ps_loaded_module_list )
		return false;*/
	return true;
}

std::uint32_t std::exports::dbg_print_ex( std::uint32_t component_id, std::uint32_t level, const char* format ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "DbgPrintEx" ) );
		if ( !function_address )
			return 0;
	}

	auto function = reinterpret_cast< std::uint32_t( * )( std::uint32_t, std::uint32_t, const char* ) >( function_address );
	return function( component_id, level, format );
}

std::uint64_t std::exports::ke_query_unbiased_interrupt_time( ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "KeQueryUnbiasedInterruptTime" ) );
		if ( !function_address )
			return 0;
	}

	auto function = reinterpret_cast< std::uint64_t( * )( ) >( function_address );
	return function( );
}

std::uint8_t std::exports::kf_raise_irql( std::uint8_t new_irql ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "KfRaiseIrql" ) );
		if ( !function_address )
			return 0;
	}

	auto function = reinterpret_cast< std::uint8_t( * )( std::uint8_t ) >( function_address );
	return function( new_irql );
}

void std::exports::ke_lower_irql( std::uint8_t new_irql ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "KeLowerIrql" ) );
		if ( !function_address )
			return;
	}

	auto function = reinterpret_cast< void( * )( std::uint8_t ) >( function_address );
	function( new_irql );
}

void std::exports::rtl_init_unicode_string( std::structs::unicode_string* destination_string, const std::uint16_t* source_string ) {
	std::uint64_t length = 0;
	while ( source_string[ length ] != L'\0' )
		length++;
	length *= sizeof( std::uint16_t );

	destination_string->length = static_cast< std::uint16_t >( length );
	destination_string->maximum_length = static_cast< std::uint16_t >( length + sizeof( std::uint16_t ) );
	destination_string->buffer = const_cast< std::uint16_t* >( source_string );
}

void std::exports::rtl_zero_memory( void* destination_string, std::uint64_t length ) {
	volatile auto ptr = reinterpret_cast< volatile unsigned char* >( destination_string );
	for ( auto i = 0; i < length; ++i )
		ptr[ i ] = 0;
}

void std::exports::rtl_copy_memory( void* destination_string, const void* source_string, std::uint64_t length ) {
	volatile auto d = reinterpret_cast< volatile std::uint8_t* >( destination_string );
	const auto s = reinterpret_cast< const std::uint8_t* >( source_string );

	for ( std::uint64_t i = 0; i < length; ++i )
		d[ i ] = s[ i ];
}

void std::exports::rtl_move_memory( void* destination_string, const void* source_string, std::uint64_t length ) {
	volatile auto d = reinterpret_cast< volatile std::uint8_t* >( destination_string );
	const auto s = reinterpret_cast< const std::uint8_t* >( source_string );

	if ( d < s ) {
		for ( std::uint64_t i = 0; i < length; ++i )
			d[ i ] = s[ i ];
	} else if ( d > s ) {
		for ( std::uint64_t i = length; i != 0; --i )
			d[ i - 1 ] = s[ i - 1 ];
	}
}

std::enums::ntstatus std::exports::ob_create_object( std::uint8_t object_type, void* object_type_address, std::structs::object_attributes* object_attributes, std::uint8_t access_mode, void* parse_context, std::uint32_t object_size, std::uint32_t page_charge, std::uint32_t tag, void** object ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "ObCreateObject" ) );
		if ( !function_address )
			return std::enums::ntstatus::status_unsuccessful;
	}

	auto function = reinterpret_cast< std::enums::ntstatus( * )( std::uint8_t, void*, std::structs::object_attributes*, std::uint8_t, void*, std::uint32_t, std::uint32_t, std::uint32_t, void** ) >( function_address );
	return function( object_type, object_type_address, object_attributes, access_mode, parse_context, object_size, page_charge, tag, object );
}

void std::exports::ob_make_temporary_object( void* object ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "ObMakeTemporaryObject" ) );
		if ( !function_address )
			return;
	}

	auto function = reinterpret_cast< void( * )( void* ) >( function_address );
	function( object );
}

void std::exports::ob_reference_object( void* object ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "ObReferenceObject" ) );
		if ( !function_address )
			return;
	}

	auto function = reinterpret_cast< void( * )( void* ) >( function_address );
	function( object );
}

std::enums::ntstatus std::exports::ob_reference_object_by_name( std::structs::unicode_string* object_name, std::uint32_t attributes, void* parsed_object, std::uint32_t access_mode, void* object_type, std::uint32_t access_mode2, void* context, void** object ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "ObReferenceObjectByName" ) );
		if ( !function_address )
			return std::enums::ntstatus::status_unsuccessful;
	}

	auto function = reinterpret_cast< std::enums::ntstatus( * )( std::structs::unicode_string*, std::uint32_t, void*, std::uint32_t, void*, std::uint32_t, void*, void** ) >( function_address );
	return function( object_name, attributes, parsed_object, access_mode, object_type, access_mode2, context, object );
}

void std::exports::obf_dereference_object( void* object ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "ObfDereferenceObject" ) );
		if ( !function_address )
			return;
	}

	auto function = reinterpret_cast< void( * )( void* ) >( function_address );
	function( object );
}

std::enums::ntstatus std::exports::io_create_driver( std::enums::ntstatus( __fastcall* entry_point )( std::structs::driver_object*, std::structs::unicode_string* ) ) {
	auto timestamp = ke_query_unbiased_interrupt_time( );
	auto pos = 0;

	std::uint16_t name_buffer[ 100 ];
	name_buffer[ pos++ ] = L'\\';
	name_buffer[ pos++ ] = L'D';
	name_buffer[ pos++ ] = L'r';
	name_buffer[ pos++ ] = L'i';
	name_buffer[ pos++ ] = L'v';
	name_buffer[ pos++ ] = L'e';
	name_buffer[ pos++ ] = L'r';
	name_buffer[ pos++ ] = L'\\';

	for ( auto i = 0; i < 8; i++ ) {
		auto digit = ( timestamp >> ( 28 - i * 4 ) ) & 0xF;
		name_buffer[ pos++ ] = digit < 10 ? ( L'0' + digit ) : ( L'A' + digit - 10 );
	}

	auto name_length = static_cast< std::uint16_t >( pos );
	if ( !name_length )
		return std::enums::ntstatus::status_unsuccessful;

	std::structs::unicode_string driver_name;
	driver_name.length = name_length * sizeof( std::uint16_t );
	driver_name.maximum_length = driver_name.length + sizeof( std::uint16_t );
	driver_name.buffer = name_buffer;

	std::structs::object_attributes object_attributes;
	object_attributes.length = sizeof( std::structs::object_attributes );
	object_attributes.root_directory = nullptr;
	object_attributes.attributes = std::enums::object_attributes::obj_case_insensitive | std::enums::object_attributes::obj_kernel_handle;
	object_attributes.object_name = &driver_name;
	object_attributes.security_descriptor = nullptr;
	object_attributes.security_quality_of_service = nullptr;

	auto object_size = sizeof( std::structs::driver_object ) + sizeof( void* ) * 10;

	void* driver_object_ptr = nullptr;
	auto status = ob_create_object( 0, io_driver_object_type, &object_attributes, 0, nullptr, object_size, 0, 0, &driver_object_ptr );
	if ( status || !driver_object_ptr )
		return status;

	auto driver_object = static_cast< std::structs::driver_object* >( driver_object_ptr );
	rtl_zero_memory( driver_object, object_size );

	driver_object->type = 4;
	driver_object->size = sizeof( std::structs::driver_object );
	driver_object->flags = 2;

	driver_object->driver_extension = reinterpret_cast< void* >( reinterpret_cast< std::uint8_t* >( driver_object ) + sizeof( std::structs::driver_object ) );
	if ( !driver_object->driver_extension ) {
		ob_make_temporary_object( driver_object );
		obf_dereference_object( driver_object );
		return std::enums::ntstatus::status_unsuccessful;
	}

	volatile auto major_function = driver_object->major_function;
	for ( auto i = 0; i <= std::enums::irp_major::irp_mj_maximum_function; i++ )
		major_function[ i ] = nullptr;

	status = entry_point( driver_object, nullptr );
	ob_make_temporary_object( driver_object );
	obf_dereference_object( driver_object );
	return status;
}

std::enums::ntstatus std::exports::io_create_device( std::structs::driver_object* driver_object, std::uint32_t device_extension_size, std::structs::unicode_string* device_name, std::enums::device_type device_type, std::uint32_t device_characteristics, bool exclusive, std::structs::device_object** device_object ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "IoCreateDevice" ) );
		if ( !function_address )
			return std::enums::ntstatus::status_unsuccessful;
	}

	auto function = reinterpret_cast< std::enums::ntstatus( * )( std::structs::driver_object*, std::uint32_t, std::structs::unicode_string*, std::enums::device_type, std::uint32_t, bool, std::structs::device_object** ) >( function_address );
	return function( driver_object, device_extension_size, device_name, device_type, device_characteristics, exclusive, device_object );
}

void std::exports::io_delete_device( std::structs::device_object* driver_object ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "IoDeleteDevice" ) );
		if ( !function_address )
			return;
	}

	auto function = reinterpret_cast< void( * )( std::structs::device_object* ) >( function_address );
	function( driver_object );
}

std::enums::ntstatus std::exports::io_create_symbolic_link( std::structs::unicode_string* sym_name, std::structs::unicode_string* device_name ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "IoCreateSymbolicLink" ) );
		if ( !function_address )
			return std::enums::ntstatus::status_unsuccessful;
	}

	auto function = reinterpret_cast< std::enums::ntstatus( * )( std::structs::unicode_string*, std::structs::unicode_string* ) >( function_address );
	return function( sym_name, device_name );
}

std::enums::ntstatus std::exports::io_delete_symbolic_link( std::structs::unicode_string* sym_name ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "IoDeleteSymbolicLink" ) );
		if ( !function_address )
			return std::enums::ntstatus::status_unsuccessful;
	}

	auto function = reinterpret_cast< std::enums::ntstatus( * )( std::structs::unicode_string* ) >( function_address );
	return function( sym_name );
}

void std::exports::iof_complete_request( std::structs::irp* irp, std::int8_t priority_boost ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "IofCompleteRequest" ) );
		if ( !function_address )
			return;
	}

	auto function = reinterpret_cast< void( * )( std::structs::irp*, std::int8_t ) >( function_address );
	function( irp, priority_boost );
}

std::structs::physical_memory_range* std::exports::mm_get_physical_memory_ranges( ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "MmGetPhysicalMemoryRanges" ) );
		if ( !function_address )
			return nullptr;
	}

	auto function = reinterpret_cast< std::structs::physical_memory_range * ( * )( ) >( function_address );
	return function( );
}

std::enums::ntstatus std::exports::mm_copy_memory( void* target_address, std::structs::mm_copy_address source_address, std::uint64_t number_of_bytes, std::uint32_t flags, std::uint64_t* number_of_bytes_transferred ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "MmCopyMemory" ) );
		if ( !function_address )
			return std::enums::ntstatus::status_unsuccessful;
	}

	auto function = reinterpret_cast< std::enums::ntstatus( * )( void*, std::structs::mm_copy_address, std::uint64_t, std::uint32_t, std::uint64_t* ) >( function_address );
	return function( target_address, source_address, number_of_bytes, flags, number_of_bytes_transferred );
}

void* std::exports::ex_allocate_pool_2( std::enums::pool_flags flags, std::uint64_t number_of_bytes, std::uint32_t tag ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "ExAllocatePool2" ) );
		if ( !function_address )
			return 0;
	}

	auto function = reinterpret_cast< void* ( * )( std::enums::pool_flags, std::uint64_t, std::uint32_t ) >( function_address );
	return function( flags, number_of_bytes, tag );
}

void* std::exports::ex_allocate_pool( std::enums::pool_type flags, std::uint64_t number_of_bytes ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "ExAllocatePool" ) );
		if ( !function_address )
			return 0;
	}

	auto function = reinterpret_cast< void* ( * )( std::enums::pool_type, std::uint64_t ) >( function_address );
	return function( flags, number_of_bytes );
}

void std::exports::ex_free_pool_with_tag( void* p, std::uint32_t rag ) {
	static std::uint64_t function_address = 0;
	if ( !function_address ) {
		function_address = resolver::mm_get_system_routine_address( encrypt( "ExFreePoolWithTag" ) );
		if ( !function_address )
			return;
	}

	auto function = reinterpret_cast< void ( * )( void*, std::uint32_t ) >( function_address );
	function( p, rag );
}