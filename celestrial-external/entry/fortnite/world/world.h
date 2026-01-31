#pragma once
#include <exception>
#include <vector>
#include <thread>
#include <mutex>

#include <entry/request/request.h>
#include <entry/fortnite/sdk/offsets/offsets.h>
#include <entry/fortnite/sdk/structs/structs.h>
#include <entry/debugging/debugging.h>
#include <entry/thread_safety/thread_safety.h>
#include <entry/fortnite/sdk/enums/enums.h>

namespace world {
	inline thread_safety<sdk::structs::world> cached_world;
	inline sdk::structs::world current_world;

	void cache( );
}