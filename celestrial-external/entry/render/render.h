#pragma once
#include <Windows.h>
#include <iostream>
#include <dwmapi.h>
#include <thread>
#include <string>
#include <algorithm>

#include <imgui.h>
#include <imgui_internal.h>
#include <d3d11.h>

#include <entry/protection/encryption/oxorany_include.h>
#include <entry/render/backends/dx11/imgui_impl_dx11.h>
#include <entry/render/backends/win32/imgui_impl_win32.h>
#include <entry/render/menu/menu.h>
#include <entry/render/visuals/visuals.h>
#include <entry/render/pickups/pickups.h>
#include <entry/render/aimbot/aimbot.h>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler( HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam );

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "dwmapi.lib")

namespace render {
	inline HWND window_handle = nullptr;
	inline ID3D11Device* device = nullptr;
	inline ID3D11DeviceContext* device_context = nullptr;
	inline IDXGISwapChain* swap_chain = nullptr;
	inline ID3D11RenderTargetView* render_target = nullptr;
	inline ImVec2 screen_size = { };
	inline ImVec2 screen_center = { };
	inline ImDrawList* draw_list = nullptr;

	inline bool is_in_screen( float x, float y ) {
		return ( x >= 0 && x < screen_size.x && y >= 0 && y < screen_size.y );
	}

	void draw_text_outlined( ImVec2 pos, ImColor outline_color, const char* text, float outline_thickness = 1.0f );
	bool setup( );
}

#include <entry/mouse/mouse.h>