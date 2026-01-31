#pragma once
#include <entry/process/process.h>
#include <entry/process/memory/offsets/offsets.h>

namespace process::memory {
	std::structs::eprocess* get_eprocess( const char* image_file_name );
	std::uint64_t get_base_address( );

	std::enums::ntstatus read_physical_address( std::uint64_t physical_address, void* buffer, std::uint64_t size );
}