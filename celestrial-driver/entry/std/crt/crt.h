#pragma once
#include <entry/std/std.h>

namespace std::crt {
	std::int32_t strcmp( const char* string, const char* string_cmp );
	std::int32_t stricmp( const char* s1, const char* s2 );
	std::int32_t strnicmp( const char* s1, const char* s2, size_t n );
	std::uint64_t strlen( const char* str );
	const char* strstr( const char* haystack, const char* needle );
	std::uint16_t* wcsstr( const std::uint16_t* haystack, const std::uint16_t* needle );
	std::uint64_t wcslen( const std::uint16_t* str );
}