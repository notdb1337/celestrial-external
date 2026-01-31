#include <entry/fortnite/camera/camera.h>

void camera::update() {
    try {
        if ( !view_matrix ) {
            auto view_state = read<std::uint64_t>( world::current_world.local_player + sdk::offsets::view_state );
            if ( view_state )
                view_matrix = read<std::uint64_t>( view_state + 0x8 );

            if ( !view_matrix )
                return;
        }

        auto projection = read<sdk::structs::fmatrix>( view_matrix + sdk::offsets::projection );

        rotation.pitch = asin( projection.z_plane.w ) * 180.0f / std::numbers::pi;
        rotation.yaw = atan2( projection.y_plane.w, projection.x_plane.w ) * 180.0f / std::numbers::pi;
        rotation.roll = 0.0f;

        location.x = projection.m[ 3 ][ 0 ];
        location.y = projection.m[ 3 ][ 1 ];
        location.z = projection.m[ 3 ][ 2 ];

        auto fov_radians = 2.0f * atanf( 1.0f / static_cast< float >( read<double>( view_matrix + sdk::offsets::fov ) ) );
        fov = ( float ) ( fov_radians * 180.0f / std::numbers::pi );
    } catch ( ... ) { }
}
