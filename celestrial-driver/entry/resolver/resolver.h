#pragma once
#include <entry/std/std.h>

extern "C" std::uint64_t get_ntoskrnl_base( );

namespace resolver {
	inline std::uint64_t ntoskrnl_base_address = 0;

	bool setup( );
	std::uint64_t mm_get_system_routine_address( const char* system_routine_name );
	std::uint64_t rtl_find_exported_routine_by_name( std::uint64_t module_base, const char* function_name );
}