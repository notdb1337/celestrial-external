#include <entry/render/visuals/visuals.h>

void render::visuals::update_colors( sdk::structs::player current_player ) {
	try {
		auto is_visible = menu::strings::visuals::visible_check ? current_player.player_is_visible : true;
		if ( is_visible ) {
			skeleton_color = ImGui::GetColorU32( menu::strings::visuals::skeleton_visible );
			box_color = ImGui::GetColorU32( menu::strings::visuals::box_visible );
			filled_box = ImGui::GetColorU32( menu::strings::visuals::filled_box_visible );
			distance_color = ImGui::GetColorU32( menu::strings::visuals::distance_visible );
			display_name_color = ImGui::GetColorU32( menu::strings::visuals::display_name_visible );
		} else {
			skeleton_color = ImGui::GetColorU32( menu::strings::visuals::skeleton_invisible );
			box_color = ImGui::GetColorU32( menu::strings::visuals::box_invisible );
			filled_box = ImGui::GetColorU32( menu::strings::visuals::filled_box_invisible );
			distance_color = ImGui::GetColorU32( menu::strings::visuals::distance_invisible );
			display_name_color = ImGui::GetColorU32( menu::strings::visuals::display_name_invisible );
		}
	} catch ( ... ) { }
}

void render::visuals::render( ) {
	try {
		targeting::reset( );
		targeting::field_of_view = render::menu::strings::aimbot::dynamic_fov ?
			( render::menu::strings::aimbot::fov * render::screen_center.x / camera::fov ) / 2.0 : render::menu::strings::aimbot::fov;

		auto aspect_ratio = render::screen_size.x / render::screen_size.y;
		sdk::math::adjusted_fov = aspect_ratio / ( 16.0f / 9.0f ) * tanf( camera::fov * static_cast< float >( std::numbers::pi ) / 360.0f );
		sdk::math::rotation_matrix = sdk::matrix::create_rotation_matrix( camera::rotation );
		actors::player::is_in_lobby = world::current_world.server_world_time ? false : true;

		for ( const auto& current_player : actors::player_actors ) {
			auto current_pawn = current_player.player_pawn;
			if ( !current_pawn )
				continue;

			auto current_state = current_player.player_state;
			if ( !current_state )
				continue;

			auto current_mesh = current_player.player_mesh;
			if ( !current_mesh )
				continue;

			actors::player::update_array( current_player );
			targeting::update_target_bone( current_player );
			if ( !is_in_screen( targeting::target_2d.x, targeting::target_2d.y ) )
				continue;

			update_colors( current_player );

			if ( menu::strings::aimbot::enable )
				targeting::update_target( current_player );

			auto is_teammate = menu::strings::visuals::ignore_teammates ? current_player.player_is_teammate : false;
			auto is_dbno = menu::strings::visuals::ignore_dbno ? current_player.player_is_dbno : false;
			auto is_dying = menu::strings::visuals::ignore_dying ? current_player.player_is_dying : false;
			if ( is_teammate || is_dbno || is_dying )
				continue;

			if ( menu::strings::visuals::enable ) {
				auto player_bounds = actors::player::get_player_bounds( );
				const auto box_width = player_bounds.max_x - player_bounds.min_x;
				const auto box_height = player_bounds.max_y - player_bounds.min_y;

				if ( menu::strings::visuals::skeleton ) {
					for ( const auto& [bone_start_id, bone_end_id] : actors::player::skeleton_pairs ) {
						auto bone_start_3d = actors::player::get_bone_position( bone_start_id );
						auto bone_end_3d = actors::player::get_bone_position( bone_end_id );

						auto start_screen = sdk::math::project_to_screen( bone_start_3d );
						auto end_screen = sdk::math::project_to_screen( bone_end_3d );

						if ( menu::strings::misc::skeleton_outline )
							draw_list->AddLine( ImVec2( start_screen.x, start_screen.y ), ImVec2( end_screen.x, end_screen.y ), ImGui::GetColorU32( menu::strings::misc::skeleton_outline_color ), menu::strings::misc::skeleton_thickness + menu::strings::misc::skeleton_outline_thickness );
						draw_list->AddLine( ImVec2( start_screen.x, start_screen.y ), ImVec2( end_screen.x, end_screen.y ), skeleton_color, menu::strings::misc::skeleton_thickness );
					}
				}

				if ( menu::strings::visuals::filled_box )
					draw_list->AddRectFilled( ImVec2( player_bounds.min_x, player_bounds.min_y ), ImVec2( player_bounds.min_x + box_width, player_bounds.min_y + box_height ), filled_box, 0, 0 );

				if ( menu::strings::visuals::box ) {
					if ( menu::strings::misc::box_outline )
						draw_list->AddRect( ImVec2( player_bounds.min_x, player_bounds.min_y ), ImVec2( player_bounds.min_x + box_width, player_bounds.min_y + box_height ), ImGui::GetColorU32( menu::strings::misc::box_outline_color ), menu::strings::misc::box_rounding, 0, menu::strings::misc::box_thickness + menu::strings::misc::box_outline_thickness );
					draw_list->AddRect( ImVec2( player_bounds.min_x, player_bounds.min_y ), ImVec2( player_bounds.min_x + box_width, player_bounds.min_y + box_height ), box_color, menu::strings::misc::box_rounding, 0, menu::strings::misc::box_thickness );
				}

				if ( menu::strings::visuals::distance ) {
					auto distance = camera::location.distance( targeting::target_3d ) / 100;
					auto text = std::to_string( distance ) + encrypt( "m" );
					auto text_size = ImGui::CalcTextSize( text.c_str( ) );

					auto text_x = player_bounds.min_x + ( box_width / 2.f ) - ( text_size.x / 2.f );
					auto text_y = player_bounds.min_y + box_height + 2.f;

					if ( menu::strings::misc::text_outline )
						draw_text_outlined( ImVec2( text_x, text_y ), menu::strings::misc::text_outline_color, text.c_str( ), menu::strings::misc::text_outline_thickness );
					draw_list->AddText( ImVec2( text_x, text_y ), distance_color, text.c_str( ) );
				}

				if ( menu::strings::visuals::display_name ) {
					auto text = actors::player::get_display_name( current_player );
					auto text_size = ImGui::CalcTextSize( text.c_str( ) );

					auto text_x = player_bounds.min_x + ( box_width / 2.f ) - ( text_size.x / 2.f );
					auto text_y = player_bounds.min_y - text_size.y - 2.f;

					if ( menu::strings::misc::text_outline )
						draw_text_outlined( ImVec2( text_x, text_y ), menu::strings::misc::text_outline_color, text.c_str( ), menu::strings::misc::text_outline_thickness );
					draw_list->AddText( ImVec2( text_x, text_y ), display_name_color, text.c_str( ) );
				}
			}

		}
	} catch ( ... ) { }
}