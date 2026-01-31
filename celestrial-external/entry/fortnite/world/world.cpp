#include <entry/fortnite/world/world.h>

void world::cache( ) {
	while ( true ) {
		try {
			sdk::structs::world current_world;

			current_world.uworld = read<std::uint64_t>( request::base_address + sdk::offsets::uworld );
			if ( !current_world.uworld )
				continue;

			current_world.owning_game_instance = read<std::uint64_t>( current_world.uworld + sdk::offsets::owning_game_instance );
			if ( !current_world.owning_game_instance )
				continue;

			auto local_players = read<sdk::structs::tarray<std::uint64_t>>( current_world.owning_game_instance + sdk::offsets::local_players );
			if ( !local_players.get_address( ) )
				continue;

			current_world.local_player = local_players.get( 0 );
			if ( !current_world.local_player )
				continue;

			current_world.player_controller = read<std::uint64_t>( current_world.local_player + sdk::offsets::player_controller );
			if ( !current_world.player_controller )
				continue;

			current_world.acknowledged_pawn = read<std::uint64_t>( current_world.player_controller + sdk::offsets::acknowledged_pawn );
			current_world.player_state = read<std::uint64_t>( current_world.acknowledged_pawn + sdk::offsets::player_state );

			auto game_state = read<std::uint64_t>( current_world.uworld + sdk::offsets::game_state );
			if ( !game_state )
				continue;

			current_world.world_time_seconds = read<double>( current_world.uworld + sdk::offsets::world_time_seconds );
			current_world.server_world_time = read<float>( game_state + sdk::offsets::server_world_time_seconds_delta );

			if ( current_world.acknowledged_pawn )
				current_world.current_weapon = read<std::uint64_t>( current_world.acknowledged_pawn + sdk::offsets::current_weapon );

			if ( current_world.current_weapon ) {
				current_world.projectile_speed = read<float>( current_world.current_weapon + sdk::offsets::projectile_speed );
				current_world.projectile_gravity = read<float>( current_world.current_weapon + sdk::offsets::projectile_gravity );
				current_world.weapon_core_animation = read<sdk::enums::e_fort_weapon_core_animation>( current_world.current_weapon + sdk::offsets::weapon_core_animation );
			}

			current_world.targeted_fort_pawn = read<std::uint64_t>( current_world.player_controller + sdk::offsets::targeted_fort_pawn );

			auto levels = read<sdk::structs::tarray<std::uint64_t>>( current_world.uworld + sdk::offsets::levels );
			if ( levels.get_address( ) ) {
				std::vector<std::uint64_t> current_levels;

				for ( auto i = 0; i < levels.size( ); ++i ) {
					auto level = levels.get( i );
					if ( level )
						current_levels.push_back( level );
				}

				current_world.levels = std::move( current_levels );
			}

			cached_world.write( current_world );
		} catch ( ... ) { }

		std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
	}
}
