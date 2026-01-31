#pragma once
#include <windows.h>
#include <vector>
#include <unordered_map>

#include <entry/request/request.h>
#include <entry/fortnite/world/world.h>
#include <entry/fortnite/sdk/math/math.h>
#include <entry/fortnite/sdk/matrix/matrix.h>
#include <entry/fortnite/actors/player/player.h>
#include <entry/fortnite/actors/pickup/pickup.h>
#include <entry/thread_safety/thread_safety.h>

namespace actors {
	inline thread_safety<std::vector<sdk::structs::player>> cached_player_actors;
	inline thread_safety<std::vector<sdk::structs::pickup>> cached_pickup_actors;

	inline std::vector<sdk::structs::player> player_actors;
	inline std::vector<sdk::structs::pickup> pickup_actors;

	void cache( );
}