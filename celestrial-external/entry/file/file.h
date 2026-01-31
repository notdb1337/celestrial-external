#pragma once
#include <windows.h>
#include <string>
#include <wintrust.h>
#include <softpub.h>
#include <filesystem>
#include <AclAPI.h>
#include <process.h>
#include <TlHelp32.h>

#pragma comment(lib, "Crypt32.lib")

#include <entry/protection/encryption/oxorany_include.h>

namespace file {
	std::wstring get_current_directory( );
	std::wstring get_discord_directory( );
	bool is_signed( const std::wstring& path );
	bool setup( std::wstring current_directory, std::wstring discord_directory );
}