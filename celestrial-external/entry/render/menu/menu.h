#pragma once
#include <windows.h>

#include <imgui.h>
#include <entry/protection/encryption/oxorany_include.h>
#include <entry/fortnite/world/world.h>
#include <entry/fortnite/camera/camera.h>
#include <entry/render/menu/widgets/widgets.h>
#include <entry/render/menu/strings/strings.h>

namespace render::menu {
	inline bool draw_menu = true;

	void render( );
}