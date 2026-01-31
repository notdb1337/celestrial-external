#pragma once
#include <windows.h>
#include <numbers>
#include <imgui.h>

#include <entry/fortnite/sdk/structs/structs.h>
#include <entry/fortnite/camera/camera.h>

namespace sdk::math {
    inline D3DMATRIX rotation_matrix = {};
    inline float adjusted_fov = 0.f;

    sdk::structs::fvector2d project_to_screen( const sdk::structs::fvector& location );
}