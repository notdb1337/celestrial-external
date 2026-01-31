#pragma once
#include <windows.h>
#include <tlhelp32.h>
#include <cstdint>
#include <string>
#include <algorithm>
#include <winternl.h> 

#include <entry/protection/encryption/oxorany_include.h>

extern "C" __int64 direct_device_control( HANDLE FileHandle, HANDLE Event, PIO_APC_ROUTINE ApcRoutine, PVOID ApcContext, PIO_STATUS_BLOCK IoStatusBlock, std::uint32_t IoControlCode, PVOID InputBuffer, std::uint32_t InputBufferLength, PVOID OutputBuffer, std::uint32_t OutputBufferLength );

namespace request {
	enum class request_type : std::int32_t {
		attach,
		read_physical_address,
		mouse_input
	};

	struct mouse_input_data {
		float x;
		float y;
		std::uint16_t button_flags;
	};

	struct request_dispatch {
		request_type type;

		const char* image_file_name;
		std::uint64_t eprocess;
		std::uint64_t base_address;
		std::uint64_t directory_table_base;

		std::uint64_t address;
		void* buffer;
		std::uint64_t size;

		mouse_input_data input_data;
	};

	inline void* device_handle = 0;

	inline std::uint64_t eprocess;
	inline std::uint64_t base_address;
	inline std::uint64_t directory_table_base;

	bool setup( );
	bool attach( const char* image_file_name );
	void read_physical_address( std::uint64_t address, void* buffer, std::uint64_t size );
	void mouse_input( mouse_input_data input_data );
}

template<typename type>
type read( std::uint64_t address ) {
	type buffer{ };
	request::read_physical_address( address, &buffer, sizeof( type ) );
	return buffer;
}