#include <entry/fortnite/sdk/math/math.h>

sdk::structs::fvector2d sdk::math::project_to_screen( const sdk::structs::fvector& location ) {
	auto& axis_x = rotation_matrix.m[ 0 ];
	auto& axis_y = rotation_matrix.m[ 1 ];
	auto& axis_z = rotation_matrix.m[ 2 ];

	auto delta = location - camera::location;

	auto transformed_x = delta.dot( sdk::structs::fvector( axis_y[ 0 ], axis_y[ 1 ], axis_y[ 2 ] ) );
	auto transformed_y = delta.dot( sdk::structs::fvector( axis_z[ 0 ], axis_z[ 1 ], axis_z[ 2 ] ) );
	auto transformed_z = max( delta.dot( sdk::structs::fvector( axis_x[ 0 ], axis_x[ 1 ], axis_x[ 2 ] ) ), 1.0f );

	auto screen_x = render::screen_center.x + transformed_x * ( render::screen_center.x / adjusted_fov ) / transformed_z;
	auto screen_y = render::screen_center.y - transformed_y * ( render::screen_center.x / adjusted_fov ) / transformed_z;

	return sdk::structs::fvector2d( screen_x, screen_y );
}