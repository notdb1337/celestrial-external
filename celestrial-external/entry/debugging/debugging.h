#pragma once
#include <windows.h>
#include <string>
#include <iostream>
#include <chrono>

#include <entry/protection/encryption/oxorany_include.h>

namespace debugging {
	void print( std::string message );
	void print_address( std::string message, std::uint64_t address );
}