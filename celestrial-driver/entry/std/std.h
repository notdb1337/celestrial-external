#pragma once
namespace std {
	using uint64_t = unsigned long long;
	using uint32_t = unsigned int;
	using uint16_t = unsigned short;
	using uint8_t = unsigned char;

	using int64_t = long long;
	using int32_t = int;
	using int16_t = short;
	using int8_t = signed char;
}

#define image_dos_signature 0x5a4d
#define image_nt_signature 0x4550
#define image_opt_header 0x020b

#define mm_copy_physical 1

#define offsetof(type, member) ((std::uint64_t)(&(((type *)0)->member)))
#define containing_record(address, type, field) \
   ((type*)((char*)(address) - offsetof(type, field)))

static std::uint16_t wide_buffer[ 256 ];
inline const std::uint16_t* to_wide( const char* string ) {
	if ( !string )
		return nullptr;

	std::uint64_t i = 0;
	for ( ; i < 255 && string[ i ] != '\0'; ++i )
		wide_buffer[ i ] = static_cast< std::uint16_t >( string[ i ] );

	wide_buffer[ i ] = 0;
	return wide_buffer;
}

#include <entry/protection/encryption/oxorany_include.h>

#include <entry/std/enums/enums.h>
#include <entry/std/structs/structs.h>
#include <entry/std/crt/crt.h>
#include <entry/std/exports/exports.h>

#define image_first_section(nt_headers) ((std::structs::image_section_header*)        \
    ((std::uint64_t)(nt_headers) +                                     \
     offsetof(std::structs::image_nt_headers64, optional_header) +                      \
     ((std::structs::image_nt_headers64*)(nt_headers))->file_header.size_of_optional_header))