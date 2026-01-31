#pragma once
#include <entry/std/std.h>
#include <entry/process/memory/offsets/offsets.h>

namespace ntoskrnl {
	std::uint64_t get_module_address( const char* module_name );
	std::uint64_t get_size( std::uint64_t address );

	bool check_pattern( const char* data, const char* pattern, const char* mask );
	std::uint64_t find_pattern( std::uint64_t address, std::uint32_t size, const char* pattern, const char* mask );
	std::uint64_t find_pattern_image( std::uint64_t address, const char* pattern, const char* mask );
}