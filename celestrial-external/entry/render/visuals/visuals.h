#pragma once
#include <windows.h>
#include <iostream>
#include <exception>

#include <entry/fortnite/actors/actors.h>
#include <entry/fortnite/camera/camera.h>
#include <entry/fortnite/actors/player/player.h>
#include <entry/fortnite/targeting/targeting.h>
#include <entry/debugging/debugging.h>

namespace render::visuals {
	inline ImU32 skeleton_color = { };
	inline ImU32 box_color = { };
	inline ImU32 filled_box = { };
	inline ImU32 distance_color = { };
	inline ImU32 display_name_color = { };

	void update_colors( sdk::structs::player current_player );
	void render( );
}