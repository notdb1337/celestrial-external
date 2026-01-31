#pragma once
#include <windows.h>

#include <entry/fortnite/sdk/structs/structs.h>

namespace targeting {
	inline float field_of_view = 0;
	inline float target_distance = FLT_MAX;
	inline sdk::structs::player target_actor = { };
	inline sdk::structs::fvector2d target_bone = { };
	inline bool target_found = false;

	inline auto target_id = -1;
	inline sdk::structs::fvector target_3d = {};
	inline sdk::structs::fvector2d target_2d = {};

	void reset( );
	void update_target_bone( sdk::structs::player current_player );
	void update_target( sdk::structs::player current_player );
}

#include <entry/render/render.h>