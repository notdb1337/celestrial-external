#pragma once
#include <entry/render/render.h>
#include <algorithm>
#include <cmath>
#include <vector>

namespace mouse {
    struct point {
        float x, y;
    };
    inline point castel_jau( const std::vector<point>& controls, float t ) {
        auto points = controls;
        for ( size_t i = 1; i < controls.size( ); ++i ) {
            for ( size_t j = 0; j < controls.size( ) - i; ++j ) {
                points[ j ].x = ( 1 - t ) * points[ j ].x + t * points[ j + 1 ].x;
                points[ j ].y = ( 1 - t ) * points[ j ].y + t * points[ j + 1 ].y;
            }
        }
        return points[ 0 ];
    }
    inline std::vector<point> get_control_points( point start, point end, int curve_points, float curve_strength ) {
        auto controls = std::vector<point>{};
        controls.push_back( start );

        auto dx = end.x - start.x;
        auto dy = end.y - start.y;
        auto distance = std::hypot( dx, dy );

        auto arch_sign = ( ( dx >= 0 ) ? 1.0f : -1.0f ) * ( ( dy >= 0 ) ? 1.0f : -1.0f );
        for ( auto i = 1; i < curve_points - 1; ++i ) {
            auto t = static_cast< float >( i ) / ( curve_points - 1 );
            auto p = point{
                start.x + dx * t,
                start.y + dy * t
            };

            auto perp_x = dy;
            auto perp_y = -dx;
            auto norm = std::hypot( perp_x, perp_y );
            if ( norm != 0 ) {
                perp_x /= norm;
                perp_y /= norm;
            }

            auto smooth_t = t * t * ( 3.0f - 2.0f * t );
            auto offset = std::sin( smooth_t * 3.14159f ) * distance * curve_strength * arch_sign;
            p.x += perp_x * offset;
            p.y += perp_y * offset;

            controls.push_back( p );
        }

        controls.push_back( end );
        return controls;

    }

    inline void apply_smoothing( sdk::structs::fvector2d target_position, float smoothness, bool bezier_curve, int curve_points, float curve_strength, const std::vector<point>& control_points) {
        static auto t = 0.0f;
        static std::vector<point> control_points_cache;
        static point previous_target{ 0, 0 };
        static point previous_desired{ 0, 0 };

        auto center_x = render::screen_center.x;
        auto center_y = render::screen_center.y;
        auto current_target = point{ static_cast< float >( target_position.x ), static_cast< float >( target_position.y ) };

        if ( current_target.x != previous_target.x || current_target.y != previous_target.y || t >= 1.0f ) {
            t = 0.0f;
            previous_target = current_target;
            auto start = point{ center_x, center_y };

            if ( bezier_curve )
                control_points_cache = control_points;
            else
                control_points_cache = { start, current_target };

            previous_desired = start;
        }

        auto smooth_factor = 1.0f / ( smoothness * 1.2f );
        auto step = smooth_factor * ( 1.0f - t * t );
        t += step;

        auto desired = castel_jau( control_points_cache, t );

        auto mouse_x = desired.x - previous_desired.x;
        auto mouse_y = desired.y - previous_desired.y;

        auto smoothing = 0.85f;
        mouse_x = mouse_x * smoothing + ( mouse_x * ( 1.0f - smoothing ) );
        mouse_y = mouse_y * smoothing + ( mouse_y * ( 1.0f - smoothing ) );

        request::mouse_input( { mouse_x, mouse_y, 0 } );
        previous_desired = desired;
    }
    inline sdk::structs::fvector apply_prediction( sdk::structs::fvector target_position, sdk::structs::fvector component_velocity, float distance, float projectile_speed, float projectile_gravity ) {
        auto time_to_target = distance / projectile_speed;
        auto bullet_drop = abs( projectile_gravity ) * ( time_to_target * time_to_target ) * 0.5;
        return sdk::structs::fvector{ target_position.x + time_to_target * component_velocity.x,
            target_position.y + time_to_target * component_velocity.y, target_position.z + time_to_target * component_velocity.z + bullet_drop };
    }
}