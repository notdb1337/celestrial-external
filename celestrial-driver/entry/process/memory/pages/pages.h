#pragma once
#include <entry/std/std.h>
#include <entry/std/classes/classes.h>
#include <entry/process/process.h>
#include <entry/process/memory/pages/structs/structs.h>

namespace process::memory::pages {
	inline constexpr std::uint64_t page_size_1gb = 0x40000000;
	inline constexpr std::uint64_t page_size_2mb = 0x200000;
	inline constexpr std::uint64_t page_size_4kb = 0x1000;

	inline constexpr std::uint16_t e_magic_mz = 0x5A4D;

	std::uint64_t translate_address( std::uint64_t directory_table_base, std::uint64_t virtual_address );
	std::uint64_t translate_page( std::uint64_t directory_table_base, std::uint64_t virtual_address, std::uint64_t& next_page );

	std::uint64_t scan_pages( );
}