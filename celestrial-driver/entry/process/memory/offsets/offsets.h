#pragma once
#include <entry/std/std.h>

namespace offsets {
	inline std::uint64_t io_driver_object_type = 0xCFC5A8;
	inline std::uint64_t ps_initial_system_process = 0xCFC420;
	inline std::uint64_t ps_loaded_module_list = 0xC2A770;

	inline std::uint64_t active_process_links = 0x448;
	inline std::uint64_t image_file_pointer = 0x5a0;
	inline std::uint64_t file_name = 0x58;
	inline std::uint64_t section_base_address = 0x520;

	inline std::uint64_t in_load_order_links = 0x0;
	inline std::uint64_t base_dll_name = 0x58;
	inline std::uint64_t dll_base = 0x30;
}