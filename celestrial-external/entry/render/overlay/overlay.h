#pragma once
#include <windows.h>
#include <entry/protection/encryption/oxorany_include.h>
#include <entry/render/render.h>

namespace render::overlay {
	HWND find_window( const char* class_name, const char* window_name );
	bool setup( );
}