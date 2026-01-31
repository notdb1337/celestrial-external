#include <entry/render/aimbot/aimbot.h>

void render::aimbot::update_weapon_config( ) {
	try {
		menu::strings::weapon_configs::weapon_config config = { };
		switch ( world::current_world.weapon_core_animation ) {
		case sdk::enums::e_fort_weapon_core_animation::e_fort_weapon_core_animation__pistol:
			config = menu::strings::weapon_configs::smg;
			break;
		case sdk::enums::e_fort_weapon_core_animation::e_fort_weapon_core_animation__smg_p90:
			config = menu::strings::weapon_configs::smg;
			break;
		case sdk::enums::e_fort_weapon_core_animation::e_fort_weapon_core_animation__shotgun:
			config = menu::strings::weapon_configs::shotgun;
			break;
		case sdk::enums::e_fort_weapon_core_animation::e_fort_weapon_core_animation__assault_rifle:
			config = menu::strings::weapon_configs::assault_rifle;
			break;
		case sdk::enums::e_fort_weapon_core_animation::e_fort_weapon_core_animation__sniper_rifle:
			config = menu::strings::weapon_configs::sniper_rifle;
			break;
		default:
			config = menu::strings::weapon_configs::other;
			break;
		}

		menu::strings::aimbot::smoothness = config.smoothness;
		menu::strings::aimbot::fov = config.fov;
		menu::strings::aimbot::fov_segments = config.fov_segments;
		menu::strings::aimbot::triggerbot = config.triggerbot;
		menu::strings::aimbot::delay = config.delay;
		menu::strings::aimbot::target_bone = config.target_bone;
	} catch ( ... ) { }
}

void render::aimbot::render( ) {
	try {
		if ( !menu::strings::aimbot::enable )
			return;

		if ( menu::strings::weapon_configs::enable )
			update_weapon_config( );

		if ( menu::strings::aimbot::filled_fov )
			draw_list->AddCircleFilled( screen_center, targeting::field_of_view, ImGui::GetColorU32( menu::strings::aimbot::filled_fov_color ), menu::strings::aimbot::fov_segments );

		if ( menu::strings::aimbot::show_fov ) {
			if ( menu::strings::misc::fov_outline ) 
				draw_list->AddCircle( screen_center, targeting::field_of_view, ImGui::GetColorU32( menu::strings::misc::fov_outline_color ), menu::strings::aimbot::fov_segments, menu::strings::misc::fov_thickness + menu::strings::misc::fov_outline_thickness );
			draw_list->AddCircle( screen_center, targeting::field_of_view, ImGui::GetColorU32( menu::strings::aimbot::fov_color ), menu::strings::aimbot::fov_segments, menu::strings::misc::fov_thickness );
		}

		auto current_state = targeting::target_actor.player_state;
		if ( !current_state )
			return;

		auto current_pawn = targeting::target_actor.player_pawn;
		if ( !current_pawn || current_pawn == world::current_world.acknowledged_pawn )
			return;

		auto current_mesh = targeting::target_actor.player_mesh;
		if ( !current_mesh )
			return;

		if ( menu::strings::aimbot::triggerbot ) {
			static auto last_shot_time = std::chrono::steady_clock::now( );
			if ( GetAsyncKeyState( menu::strings::aimbot::triggerbot_hotkey ) & 0x8000 ) {
				if ( world::current_world.targeted_fort_pawn ) {
					auto now = std::chrono::steady_clock::now( );
					auto elapsed = std::chrono::duration_cast< std::chrono::milliseconds >( now - last_shot_time ).count( );
					if ( elapsed >= menu::strings::aimbot::delay ) {
						request::mouse_input( { 0, 0, 0x1 } );
						request::mouse_input( { 0, 0, 0x2 } );
						last_shot_time = now;
					}
				}
			} else
				last_shot_time = std::chrono::steady_clock::now( );
		}

		auto is_visible = menu::strings::aimbot::ignore_invisible ? targeting::target_actor.player_is_visible : true;
		auto is_teammate = menu::strings::aimbot::ignore_teammates ? targeting::target_actor.player_is_teammate : false;
		auto is_dbno = menu::strings::aimbot::ignore_dbno ? targeting::target_actor.player_is_dbno : false;
		auto is_dying = menu::strings::aimbot::ignore_dying ? targeting::target_actor.player_is_dying : false;
		if ( !is_visible || is_teammate || is_dbno || is_dying )
			return;

		if ( is_in_screen( targeting::target_bone.x, targeting::target_bone.y ) && targeting::target_found && targeting::target_2d.x != 0 && world::current_world.acknowledged_pawn ) {
			std::vector<mouse::point> control_points = { };

			if ( menu::strings::aimbot::bezier_curve ) { 
				auto start = mouse::point{ screen_center.x, screen_center.y };
				auto end = mouse::point{ static_cast< float >( targeting::target_bone.x ), static_cast< float >( targeting::target_bone.y ) };
				control_points = mouse::get_control_points( start, end, menu::strings::aimbot::curve_points, menu::strings::aimbot::curve_strength );
			}

			if ( menu::strings::aimbot::target_line ) {
				if ( menu::strings::aimbot::bezier_curve ) {
					constexpr auto resolution = 50;
					for ( auto i = 1; i <= resolution; ++i ) {
						auto t0 = ( i - 1 ) / static_cast< float >( resolution );
						auto t1 = i / static_cast< float >( resolution );
						auto p0 = mouse::castel_jau( control_points, t0 );
						auto p1 = mouse::castel_jau( control_points, t1 );

						if ( menu::strings::misc::target_line_outline )
							draw_list->AddLine( ImVec2( p0.x, p0.y ), ImVec2( p1.x, p1.y ), ImGui::GetColorU32( menu::strings::misc::target_line_outline_color ), menu::strings::misc::target_line_thickness + menu::strings::misc::target_line_outline_thickness );
						draw_list->AddLine( ImVec2( p0.x, p0.y ), ImVec2( p1.x, p1.y ), ImGui::GetColorU32( menu::strings::aimbot::target_line_color ), menu::strings::misc::target_line_thickness );
					}
				} else {
					if ( menu::strings::misc::target_line_outline )
						draw_list->AddLine( screen_center, ImVec2( targeting::target_bone.x, targeting::target_bone.y ), ImGui::GetColorU32( menu::strings::misc::target_line_outline_color ), menu::strings::misc::target_line_thickness + menu::strings::misc::target_line_outline_thickness );
					draw_list->AddLine( screen_center, ImVec2( targeting::target_bone.x, targeting::target_bone.y ), ImGui::GetColorU32( menu::strings::aimbot::target_line_color ), menu::strings::misc::target_line_thickness );
				}
			}

			if ( GetAsyncKeyState( menu::strings::aimbot::aimbot_hotkey ) & 0x8000 ) {
				mouse::apply_smoothing( targeting::target_bone, menu::strings::aimbot::smoothness, menu::strings::aimbot::bezier_curve,
					menu::strings::aimbot::curve_points, menu::strings::aimbot::curve_strength, control_points );
			}
		}
	} catch ( ... ) { }
}