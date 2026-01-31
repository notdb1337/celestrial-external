#pragma once
#include <entry/std/std.h>

namespace device::dispatch::request {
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
}