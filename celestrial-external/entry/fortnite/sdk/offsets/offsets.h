#pragma once
#include <cstdint>

namespace sdk::offsets {
    inline std::uint64_t uworld = 0x173AF320;
    inline std::uint64_t bone_array = 0x5e8; // component_space_transforms_array
    inline std::uint64_t component_to_world = 0x1e0;

    inline std::uint64_t owning_game_instance = 0x250;
    inline std::uint64_t local_players = 0x38;
    inline std::uint64_t game_state = 0x1d8;
    inline std::uint64_t player_controller = 0x30;
    inline std::uint64_t acknowledged_pawn = 0x350;
    inline std::uint64_t mesh = 0x328;
    inline std::uint64_t player_state = 0x2c8;
    inline std::uint64_t levels = 0x1F0;
    inline std::uint64_t pawn_private = 0x320;
    inline std::uint64_t root_component = 0x1b0;
    inline std::uint64_t component_velocity = 0x180;
    inline std::uint64_t projectile_speed = 0x1e30;
    inline std::uint64_t projectile_gravity = 0x20c8;

    inline std::uint64_t view_state = 0xd0;
    inline std::uint64_t projection = 0x930;
    inline std::uint64_t fov = 0x730;

    inline std::uint64_t targeted_fort_pawn = 0x18d0;

    inline std::uint64_t world_time_seconds = 0x190;
    inline std::uint64_t last_render_time_on_screen = 0x32c;
    inline std::uint64_t team_index = 0x1291;

    inline std::uint64_t player_name = 0xb40;
    inline std::uint64_t server_world_time_seconds_delta = 0x2e0;

    inline std::uint64_t current_weapon = 0xaf0;
    inline std::uint64_t weapon_core_animation = 0x16d8;

    inline std::uint64_t b_is_dbno = 0x9a1;
    inline std::uint64_t b_is_dying = 0x728;

    inline std::uint64_t revive_from_dbno_time = 0x4f50;
    inline std::uint64_t default_fly_time = 0x5d4;
    inline std::uint64_t actors = 0x208;

    inline std::uint64_t primary_pickup_item_entry = 0x370;
    inline std::uint64_t item_name = 0x40;
    inline std::uint64_t relative_location = 0x138;
}