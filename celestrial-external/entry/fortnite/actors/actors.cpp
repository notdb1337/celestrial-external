#include <entry/fortnite/actors/actors.h>

void actors::cache( ) {
    while ( true ) {
        try {
            std::vector<sdk::structs::player> player_actors;
            std::vector<sdk::structs::pickup> pickup_actors;

            const auto current_world = world::cached_world.read( );

            auto levels = current_world.levels;
            if ( !levels.data( ) || levels.empty( ) )
                continue;

            for ( const auto& level : levels ) {
                if ( !level )
                    continue;

                auto actors = read<sdk::structs::tarray<std::uint64_t>>( level + sdk::offsets::actors );
                if ( !actors.get_address( ) )
                    continue;

                std::vector<std::uint64_t> valid_actors;

                for ( auto i = 0ul; i < actors.size( ); ++i ) {
                    auto actor = actors.get( i );
                    if ( actor )
                        valid_actors.push_back( actor );
                }

                for ( const auto& actor : valid_actors ) {
                    auto is_player = read<float>( actor + sdk::offsets::revive_from_dbno_time ) == 10.f;
                    if ( is_player ) {
                        if ( actor == world::current_world.acknowledged_pawn )
                            continue;

                        sdk::structs::player current_player = { };

                        current_player.player_pawn = actor;
                        current_player.player_state = read<std::uint64_t>( actor + sdk::offsets::player_state );
                        if ( !current_player.player_state )
                            continue;

                        current_player.player_mesh = read<std::uint64_t>( actor + sdk::offsets::mesh );
                        if ( !current_player.player_mesh )
                            continue;

                        current_player.player_root_component = read<std::uint64_t>( actor + sdk::offsets::root_component );
                        if ( !current_player.player_root_component )
                            continue;

                        current_player.player_component_velocity = read<sdk::structs::fvector>( current_player.player_root_component + sdk::offsets::component_velocity );
                        current_player.player_is_visible = player::is_visible( current_player );
                        current_player.player_is_teammate = player::is_teammate( current_player );
                        current_player.player_is_dbno = player::is_dbno( current_player );
                        current_player.player_is_dying = player::is_dying( current_player );

                        player_actors.emplace_back( current_player.player_pawn, current_player.player_state, current_player.player_mesh,
                            current_player.player_root_component, current_player.player_component_velocity, current_player.player_is_visible,
                            current_player.player_is_teammate, current_player.player_is_dbno, current_player.player_is_dying );
                    }

                    if ( render::menu::strings::world::pickups ) {
                        auto is_pickup = read<float>( actor + sdk::offsets::default_fly_time ) == 1.5f;
                        if ( is_pickup ) {
                            sdk::structs::pickup current_pickup = { };

                            current_pickup.pickup_root_component = read<std::uint64_t>( actor + sdk::offsets::root_component );

                            auto pickup_primary_pickup_item_entry = read<sdk::structs::f_fort_item_entry>( actor + sdk::offsets::primary_pickup_item_entry );
                            current_pickup.pickup_item_definition = pickup_primary_pickup_item_entry.item_definition;
                            if ( !current_pickup.pickup_item_definition )
                                continue;

                            current_pickup.pickup_item_name = pickup::get_item_name( current_pickup );

                            pickup_actors.emplace_back( current_pickup.pickup_root_component, current_pickup.pickup_item_definition, current_pickup.pickup_item_name );
                        }
                    }
                }
            }

            cached_player_actors.write( player_actors );
            cached_pickup_actors.write( pickup_actors );
        } catch ( ... ) { }

        std::this_thread::sleep_for( std::chrono::milliseconds( 1 ) );
    }
}