#pragma once
#include <windows.h>
#include <cstdint>

#include <entry/fortnite/sdk/offsets/offsets.h>
#include <entry/fortnite/sdk/structs/structs.h>
#include <entry/fortnite/sdk/matrix/matrix.h>
#include <entry/fortnite/sdk/math/math.h>
#include <entry/fortnite/sdk/enums/enums.h>

namespace actors::player {
	const std::vector<std::pair<int, int>> skeleton_pairs = {
		{ 66, 35 }, { 35, 10 }, { 10, 11 }, { 66, 64 },
		{ 64, 39 }, { 39, 40 }, { 66, 2 }, { 2, 71 },
		{ 71, 74 }, { 74, 75 }, { 2, 78 }, { 78, 81 }, { 81, 82 },
	};

	inline std::uint64_t bone_array = 0;
	inline sdk::structs::ftransform component_to_world;
	inline bool is_in_lobby;

	void update_array( sdk::structs::player current_player );
	sdk::structs::fvector get_bone_position( int bone_index );
	sdk::structs::actor_bounds get_player_bounds( );
	std::string get_display_name( sdk::structs::player current_player );

	bool is_visible( sdk::structs::player current_player );
	bool is_teammate( sdk::structs::player current_player );
	bool is_dbno( sdk::structs::player current_player );
	bool is_dying( sdk::structs::player current_player );
}