#pragma once
#include <entry/resolver/resolver.h>
#include <entry/process/memory/offsets/offsets.h>
#include <entry/ntoskrnl/ntoskrnl.h>

namespace std::exports {
	inline void* io_driver_object_type = nullptr;
	inline void* ps_initial_system_process = nullptr;
	inline void* ps_loaded_module_list = nullptr;

	bool setup( );

	std::uint32_t dbg_print_ex( std::uint32_t component_id, std::uint32_t level, const char* format );

	std::uint64_t ke_query_unbiased_interrupt_time( );
	std::uint8_t kf_raise_irql( std::uint8_t new_irql );
	void ke_lower_irql( std::uint8_t new_irql );

	void rtl_init_unicode_string( std::structs::unicode_string* destination_string, const std::uint16_t* source_string );
	void rtl_zero_memory( void* destination_string, std::uint64_t length );
	void rtl_copy_memory( void* destination_string, const void* source_string, std::uint64_t length );
	void rtl_move_memory( void* destination_string, const void* source_string, std::uint64_t length );

	std::enums::ntstatus ob_create_object( std::uint8_t object_type, void* object_type_address, std::structs::object_attributes* object_attributes, std::uint8_t access_mode, void* parse_context, std::uint32_t object_size, std::uint32_t page_charge, std::uint32_t tag, void** object );
	void ob_make_temporary_object( void* object );
	void ob_reference_object( void* object );
	std::enums::ntstatus ob_reference_object_by_name( std::structs::unicode_string* object_name, std::uint32_t attributes, void* parsed_object, std::uint32_t access_mode, void* object_type, std::uint32_t access_mode2, void* context, void** object );
	void obf_dereference_object( void* object );

	std::enums::ntstatus io_create_driver( std::enums::ntstatus( __fastcall* entry_point )( std::structs::driver_object*, std::structs::unicode_string* ) );
	std::enums::ntstatus io_create_device( std::structs::driver_object* driver_object, std::uint32_t device_extension_size, std::structs::unicode_string* device_name, std::enums::device_type device_type, std::uint32_t device_characteristics, bool exclusive, std::structs::device_object** device_object );
	void io_delete_device( std::structs::device_object* driver_object );
	std::enums::ntstatus io_create_symbolic_link( std::structs::unicode_string* sym_name, std::structs::unicode_string* device_name );
	std::enums::ntstatus io_delete_symbolic_link( std::structs::unicode_string* sym_name );
	void iof_complete_request( std::structs::irp* irp, std::int8_t priority_boost );

	std::structs::physical_memory_range* mm_get_physical_memory_ranges( );
	std::enums::ntstatus mm_copy_memory( void* target_address, std::structs::mm_copy_address source_address, std::uint64_t number_of_bytes, std::uint32_t flags, std::uint64_t* number_of_bytes_transferred );

	void* ex_allocate_pool_2( std::enums::pool_flags flags, std::uint64_t number_of_bytes, std::uint32_t tag );
	void* ex_allocate_pool( std::enums::pool_type flags, std::uint64_t number_of_bytes );
	void ex_free_pool_with_tag( void* p, std::uint32_t rag );
}