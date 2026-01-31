#include <entry/render/pickups/pickups.h>

void render::pickups::render( ) {
	try {
		if ( !menu::strings::world::pickups )
			return;

		for ( const auto& pickup : actors::pickup_actors ) {
			auto pickup_root_component = pickup.pickup_root_component;
			if ( !pickup_root_component )
				continue;

			auto pickup_item_definition = pickup.pickup_item_definition;
			if ( !pickup_item_definition )
				continue;

			auto pickup_item_name = pickup.pickup_item_name;

			auto relative_location = read<sdk::structs::fvector>( pickup_root_component + sdk::offsets::relative_location );
			auto relative_location_projected = sdk::math::project_to_screen( relative_location );

			auto pickup_distance = camera::location.distance( relative_location ) / 100;

			auto distance = std::to_string( pickup_distance ) + encrypt( "m" );
			auto text = pickup_item_name + encrypt( " (" ) + distance + encrypt( ")" );
			auto text_size = ImGui::CalcTextSize( text.c_str( ) );

			auto screen_position = ImVec2(
				relative_location_projected.x - ( float )( text_size.x / 2.0f ),
				relative_location_projected.y - ( float )( text_size.y / 2.0f )
			);

			render::draw_list->AddText( screen_position, ImColor( 255, 255, 255, 255 ), text.c_str( ) );
		}
	} catch ( ... ) { }
}