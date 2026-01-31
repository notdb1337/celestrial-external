#pragma once
#include <windows.h>
#include <vector>
#include <numbers>

#include <entry/request/request.h>
#include <entry/fortnite/world/world.h>
#include <entry/render/render.h>
#include <entry/fortnite/sdk/structs/structs.h>

namespace camera {
	inline sdk::structs::fvector location = {};
	inline sdk::structs::frotator rotation = {};
	inline float fov = 0.f;

	inline std::uint64_t view_matrix = 0;

	void update( );
}