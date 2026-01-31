#include <entry/fortnite/actors/player/player.h>

void actors::player::update_array( sdk::structs::player current_player ) {
	try {
		if ( !current_player.player_mesh )
			return;

		bone_array = read<std::uint64_t>( current_player.player_mesh + sdk::offsets::bone_array );
		if ( !bone_array )
			bone_array = read<std::uint64_t>( current_player.player_mesh + sdk::offsets::bone_array + 0x10 );
		component_to_world = read<sdk::structs::ftransform>( current_player.player_mesh + sdk::offsets::component_to_world );
	} catch ( ... ) { }
}

sdk::structs::fvector actors::player::get_bone_position( int bone_index ) {
	try {
		if ( !bone_array )
			return { };

		auto bone = read<sdk::structs::ftransform>( bone_array + ( bone_index * sizeof( sdk::structs::ftransform ) ) );
		auto matrix = sdk::matrix::matrix_multiplication( bone.to_matrix_with_scale( ), component_to_world.to_matrix_with_scale( ) );
		return sdk::structs::fvector( matrix._41, matrix._42, matrix._43 );
	} catch ( ... ) { }
}

sdk::structs::actor_bounds actors::player::get_player_bounds( ) {
	try {
		const std::vector<int> bone_indices = { 110, 71, 78, 72, 79, 83, 76, 9, 38, 33, 62 };
		std::vector<sdk::structs::fvector2d> bone_screen_cords( bone_indices.size( ) );

		std::transform( bone_indices.begin( ), bone_indices.end( ), bone_screen_cords.begin( ), [ & ] ( int index ) {
			return sdk::math::project_to_screen( get_bone_position( index ) );
			} );

		auto [min_x, max_x] = std::minmax_element( bone_screen_cords.begin( ), bone_screen_cords.end( ), [ ] ( const auto& a, const auto& b ) { return a.x < b.x; } );
		auto [min_y, max_y] = std::minmax_element( bone_screen_cords.begin( ), bone_screen_cords.end( ), [ ] ( const auto& a, const auto& b ) { return a.y < b.y; } );

		const auto box_height = max_y->y - min_y->y;
		const auto box_width = max_x->x - min_x->x;

		const auto width_offset = box_width * 0.175f;
		const auto height_offset_top = box_height * 0.125f;
		const auto height_offset_bottom = box_height * 0.05f;

		return {
			min_x->x - width_offset,
			max_x->x + width_offset,
			min_y->y - height_offset_top,
			max_y->y + height_offset_bottom
		};
	} catch ( ... ) { }
}

std::string actors::player::get_display_name( sdk::structs::player current_player ) {
	try {
		if ( !current_player.player_state )
			return encrypt( "bot / ai" );

		int v25;
		char v21;
		int v22;
		__int64 v6;

		std::uint64_t src;
		int size;

		if ( current_player.player_state ) {
			if ( is_in_lobby ) {
				size = read<int>( current_player.player_state + 0x340 + 0x8 );
				if ( !size || size > 100 )
					return encrypt( "bot / ai" );

				src = read<std::uint64_t>( current_player.player_state + 0x340 );
				if ( !src )
					return encrypt( "bot / ai" );
			}
			else {
				const auto& __routine = read<std::uint64_t>( current_player.player_state + sdk::offsets::player_name );
				if ( !__routine )
					return encrypt( "bot / ai" );

				size = read<int>( __routine + 0x10 );
				if ( !size || size > 100 )
					return encrypt( "bot / ai" );

				src = read<std::uint64_t>( __routine + 0x8 );
				if ( !src )
					return encrypt( "bot / ai" );
			}

			if ( size > 0 && size < 100 ) {
				std::unique_ptr<wchar_t[ ]> dst( new ( std::nothrow ) wchar_t[ size ] );
				request::read_physical_address( src, dst.get( ), size * sizeof( wchar_t ) );

				v6 = size;
				v21 = v6 - 1;
				v22 = 0;

				if ( v6 == 0 )
					v21 = 0;

				auto v23 = ( std::uint16_t* ) ( dst.get( ) );
				for ( auto i = v21 & 3;; *v23++ += i & 7 ) {
					v25 = v6 - 1;
					if ( v6 == 0 )
						v25 = 0;
					if ( v22 >= v25 )
						break;

					i += 3;
					++v22;
				}

				std::wstring conversion( dst.get( ) );
				return std::string( conversion.begin( ), conversion.end( ) );
			}
		}

		return encrypt( "bot / ai" );
	} catch ( ... ) { }
}

bool actors::player::is_visible( sdk::structs::player current_player ) {
	try {
		if ( !current_player.player_mesh )
			return false;

		auto last_render_time_on_screen = read<float>( current_player.player_mesh + sdk::offsets::last_render_time_on_screen );
		return world::current_world.world_time_seconds - last_render_time_on_screen <= 0.06f;
	} catch ( ... ) { }
}

bool actors::player::is_teammate( sdk::structs::player current_player ) {
	try {
		if ( !world::current_world.player_state || !world::current_world.player_state )
			return false;

		auto team_index = read<char>( current_player.player_state + sdk::offsets::team_index );
		auto local_team_index = read<char>( world::current_world.player_state + sdk::offsets::team_index );
		return team_index == local_team_index;
	} catch ( ... ) { }
}

bool actors::player::is_dbno( sdk::structs::player current_player ) {
	try {
		if ( !current_player.player_pawn )
			return false;

		return ( read<std::uint8_t>( current_player.player_pawn + sdk::offsets::b_is_dbno ) >> 0x7 ) & 1;
	} catch ( ... ) { }
}

bool actors::player::is_dying( sdk::structs::player current_player ) {
	try {
		if ( !current_player.player_pawn )
			return false;

		return ( read<std::uint8_t>( current_player.player_pawn + sdk::offsets::b_is_dying ) >> 0x5 ) & 1;
	} catch ( ... ) { }
}