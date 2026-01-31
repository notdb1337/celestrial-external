#include <entry/fortnite/targeting/targeting.h>

void targeting::reset( ) {
	try {
		target_distance = FLT_MAX;
		target_actor = { };
		target_bone = { };
		target_found = false;

		target_id = -1;
		target_3d = { };
		target_2d = { };
	} catch ( ... ) { }
}

void targeting::update_target_bone( sdk::structs::player current_player ) {
	try {
		static const int bone_ids[ ] = { 110, 66, 65, 2, 0 };

		auto selection = render::menu::strings::aimbot::target_bone;
		if ( selection >= 0 && selection <= 4 ) {
			target_id = bone_ids[ selection ];
			target_3d = actors::player::get_bone_position( target_id );

			if ( render::menu::strings::aimbot::prediction && world::current_world.projectile_speed != 0 && world::current_world.projectile_gravity != 0 ) {
				auto distance = camera::location.distance( target_3d ) / 100;
				auto target_predicted = mouse::apply_prediction( target_3d, current_player.player_component_velocity, distance,
					world::current_world.projectile_speed, world::current_world.projectile_gravity );
				target_2d = sdk::math::project_to_screen( target_predicted );
			}
			else
				target_2d = sdk::math::project_to_screen( target_3d );
		} else if ( selection == 5 ) {
			auto closest_distance = FLT_MAX;
			auto closest_id = -1;
			sdk::structs::fvector closest_3d{};
			sdk::structs::fvector2d closest_2d{};

			for ( auto bone : bone_ids ) {
				auto bone3d = actors::player::get_bone_position( bone );
				auto bone2d = sdk::math::project_to_screen( bone3d );
				if ( !render::is_in_screen( bone2d.x, bone2d.y ) )
					continue;

				auto dx = bone2d.x - render::screen_center.x;
				auto dy = bone2d.y - render::screen_center.y;
				auto distance = dx * dx + dy * dy;
				if ( distance < closest_distance ) {
					closest_distance = distance;
					closest_id = bone;
					closest_3d = bone3d;
					closest_2d = bone2d;
				}
			}

			if ( closest_id >= 0 ) {
				target_id = closest_id;
				target_3d = closest_3d;
				if ( render::menu::strings::aimbot::prediction && world::current_world.projectile_speed != 0 && world::current_world.projectile_gravity != 0 ) {
					auto distance = camera::location.distance( target_3d ) / 100;
					auto target_predicted = mouse::apply_prediction( target_3d, current_player.player_component_velocity, distance,
						world::current_world.projectile_speed, world::current_world.projectile_gravity );
					target_2d = sdk::math::project_to_screen( target_predicted );
				} else
					target_2d = closest_2d;
			}
		}
	} catch ( ... ) { }
}

void targeting::update_target( sdk::structs::player current_player ) {
	try {
		auto dx = target_2d.x - render::screen_center.x;
		auto dy = target_2d.y - render::screen_center.y;
		auto distance = sqrtf( dx * dx + dy * dy );
		if ( distance <= field_of_view && distance < target_distance ) {
			target_distance = distance;
			target_actor = current_player;
			target_bone = target_2d;
			target_found = true;
		}
	} catch ( ... ) { }
}