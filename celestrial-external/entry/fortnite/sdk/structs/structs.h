#pragma once
#include <windows.h>      
#include <cstdint>     
#include <cmath>          
#include <algorithm>  
#include <numbers>         
#include <vector>       
#include <stdexcept>       
#include <bit>            
#include <d3d9types.h> 

#include <entry/request/request.h>
#include <entry/fortnite/sdk/enums/enums.h>

namespace sdk::structs {
    template<class type>
    class tarray {
    public:
        tarray( ) : data( ), count( ), max_count( ) { }
        tarray( type* data, std::uint32_t count, std::uint32_t max_count ) :
            data( data ), count( count ), max_count( max_count ) { }

        type get( std::uint64_t i ) {
            return read< type >( reinterpret_cast< std::uint64_t >( data ) + ( i * sizeof( type ) ) );
        }

        std::vector<type> get_all( ) const {
            if ( this->count > this->max_count )
                return {};

            std::vector<type> buffer( this->count );

            request::read_physical_address( reinterpret_cast< std::uint64_t >( data ), reinterpret_cast< void** >( buffer.data( ) ), sizeof( type ) * count );
            return buffer;
        }

        std::uint64_t get_address( ) {
            return reinterpret_cast< std::uint64_t >( this->data );
        }

        std::uint32_t size( ) const {
            return this->count;
        };

        std::uint32_t max_size( ) const {
            return this->max_count;
        };

        bool is_valid( ) const {
            return this->data != nullptr;
        };

        type* data;
        std::uint32_t count;
        std::uint32_t max_count;
    };

    class fvector {
    public:
        double x, y, z;

        fvector( ) = default;
        fvector( double _x, double _y, double _z ) : x( _x ), y( _y ), z( _z ) { }

        fvector operator+( const fvector& v ) const { return { x + v.x, y + v.y, z + v.z }; }
        fvector operator-( const fvector& v ) const { return { x - v.x, y - v.y, z - v.z }; }
        fvector operator*( double scalar ) const { return { x * scalar, y * scalar, z * scalar }; }
        fvector operator/( double scalar ) const { return { x / scalar, y / scalar, z / scalar }; }

        fvector& operator*=( double scalar ) { x *= scalar; y *= scalar; z *= scalar; return *this; }
        fvector& operator+=( const fvector& v ) { x += v.x; y += v.y; z += v.z; return *this; }
        fvector& operator-=( const fvector& v ) { x -= v.x; y -= v.y; z -= v.z; return *this; }

        bool operator==( const fvector& v ) const { return x == v.x && y == v.y && z == v.z; }
        bool operator!=( const fvector& v ) const { return !( *this == v ); }

        double dot( const fvector& v ) const { return x * v.x + y * v.y + z * v.z; }
        double distance( const fvector& v ) const { return ( *this - v ).length( ); }
        double length( ) const { return std::sqrt( x * x + y * y + z * z ); }

        void add_scale( const fvector& v, float scale ) {
            x += v.x * scale; y += v.y * scale; z += v.z * scale;
        }
    };

    class fvector2d {
    public:
        double x, y;

        fvector2d( ) = default;
        fvector2d( double _x, double _y ) : x( _x ), y( _y ) { }

        fvector2d operator+( const fvector2d& v ) const { return { x + v.x, y + v.y }; }
        fvector2d operator-( const fvector2d& v ) const { return { x - v.x, y - v.y }; }
        fvector2d operator*( double scalar ) const { return { x * scalar, y * scalar }; }
        fvector2d operator/( double scalar ) const { return { x / scalar, y / scalar }; }

        fvector2d& operator*=( double scalar ) { x *= scalar; y *= scalar; return *this; }
        fvector2d& operator+=( const fvector2d& v ) { x += v.x; y += v.y; return *this; }
        fvector2d& operator-=( const fvector2d& v ) { x -= v.x; y -= v.y; return *this; }

        bool operator==( const fvector2d& v ) const { return x == v.x && y == v.y; }
        bool operator!=( const fvector2d& v ) const { return !( *this == v ); }

        double dot( const fvector2d& v ) const { return x * v.x + y * v.y; }
        double distance( const fvector2d& v ) const { return std::sqrt( ( v.x - x ) * ( v.x - x ) + ( v.y - y ) * ( v.y - y ) ); }
        double length( ) const { return std::sqrt( x * x + y * y ); }

        static fvector2d from_angle( double angle, double magnitude = 1.0f ) {
            return fvector2d( cos( angle ) * magnitude, sin( angle ) * magnitude );
        }
    };

    class frotator {
    public:
        double pitch, yaw, roll;

        frotator( ) = default;
        frotator( double pitch, double yaw, double roll ) : pitch( pitch ), yaw( yaw ), roll( roll ) { }

        frotator operator+( const frotator& r ) const { return { pitch + r.pitch, yaw + r.yaw, roll + r.roll }; }
        frotator operator-( const frotator& r ) const { return { pitch - r.pitch, yaw - r.yaw, roll - r.roll }; }
        frotator operator*( double scalar ) const { return { pitch * scalar, yaw * scalar, roll * scalar }; }
        frotator operator/( double scalar ) const { return { pitch / scalar, yaw / scalar, roll / scalar }; }

        frotator& operator*=( double scalar ) { pitch *= scalar; yaw *= scalar; roll *= scalar; return *this; }
        frotator& operator+=( const frotator& r ) { pitch += r.pitch; yaw += r.yaw; roll += r.roll; return *this; }
        frotator& operator-=( const frotator& r ) { pitch -= r.pitch; yaw -= r.yaw; roll -= r.roll; return *this; }

        bool operator==( const frotator& r ) const { return pitch == r.pitch && yaw == r.yaw && roll == r.roll; }
        bool operator!=( const frotator& r ) const { return !( *this == r ); }

        double dot( const frotator& r ) const { return pitch * r.pitch + yaw * r.yaw + roll * r.roll; }
        double distance( const frotator& r ) const { return ( *this - r ).length( ); }
        double length( ) const { return std::sqrt( pitch * pitch + yaw * yaw + roll * roll ); }

        static frotator find_rotation( const fvector& start, const fvector& target ) {
            fvector dir = ( target - start ) / ( target - start ).length( );
            return {
                std::atan2( dir.z, std::sqrt( dir.x * dir.x + dir.y * dir.y ) ) * ( 180.0 / std::numbers::pi ),
                std::atan2( dir.y, dir.x ) * ( 180.0 / std::numbers::pi ),
                0.0
            };
        }

        static double clamp_angle( double value, double min, double max ) {
            return std::clamp( value, min, max );
        }

        static frotator clamp_rotation( const frotator& start, const frotator& end, double scale_pitch, double scale_yaw ) {
            frotator delta = end - start;

            delta.yaw = std::fmod( delta.yaw + 360.0, 360.0 );
            if ( delta.yaw > 180.0 ) delta.yaw -= 360.0;

            delta.pitch = clamp_angle( delta.pitch, -74.0, 74.0 );
            return {
                delta.pitch / scale_pitch + start.pitch,
                delta.yaw / scale_yaw + start.yaw,
                0.0
            };
        }

        static void normalize_rotation( frotator& in ) {
            in.pitch = std::fmod( in.pitch + 180.0, 360.0 ) - 180.0;
            in.yaw = std::fmod( in.yaw + 180.0, 360.0 ) - 180.0;
            in.roll = std::fmod( in.roll + 180.0, 360.0 ) - 180.0;
        }
    };

    struct fplane : fvector {
        double w;
    };

    struct ftransform {
        fplane rot;
        fvector translation;
        std::uint8_t pad[ 8 ];
        fvector scale;
        std::uint8_t pad2[ 8 ];

        D3DMATRIX to_matrix_with_scale( ) const {
            fvector scale_3d (
                ( scale.x == 0.0 ) ? 1.0 : scale.x,
                ( scale.y == 0.0 ) ? 1.0 : scale.y,
                ( scale.z == 0.0 ) ? 1.0 : scale.z
            );

            double x2 = rot.x + rot.x;
            double y2 = rot.y + rot.y;
            double z2 = rot.z + rot.z;
            double xx2 = rot.x * x2;
            double yy2 = rot.y * y2;
            double zz2 = rot.z * z2;
            double yz2 = rot.y * z2;
            double wx2 = rot.w * x2;
            double xy2 = rot.x * y2;
            double wz2 = rot.w * z2;
            double xz2 = rot.x * z2;
            double wy2 = rot.w * y2;

            D3DMATRIX m;

            m._41 = translation.x;
            m._42 = translation.y;
            m._43 = translation.z;

            m._11 = ( 1.0 - ( yy2 + zz2 ) ) * scale_3d.x;
            m._22 = ( 1.0 - ( xx2 + zz2 ) ) * scale_3d.y;
            m._33 = ( 1.0 - ( xx2 + yy2 ) ) * scale_3d.z;

            m._32 = ( yz2 - wx2 ) * scale_3d.z;
            m._23 = ( yz2 + wx2 ) * scale_3d.y;

            m._21 = ( xy2 - wz2 ) * scale_3d.y;
            m._12 = ( xy2 + wz2 ) * scale_3d.x;

            m._31 = ( xz2 + wy2 ) * scale_3d.z;
            m._13 = ( xz2 - wy2 ) * scale_3d.x;

            m._14 = 0.0f;
            m._24 = 0.0f;
            m._34 = 0.0f;
            m._44 = 1.0f;

            return m;
        }
    };

    struct alignas( 16 ) matrix_elements {
        double m11, m12, m13, m14;
        double m21, m22, m23, m24;
        double m31, m32, m33, m34;
        double m41, m42, m43, m44;

        matrix_elements( ) : m11( 0 ), m12( 0 ), m13( 0 ), m14( 0 ),
            m21( 0 ), m22( 0 ), m23( 0 ), m24( 0 ),
            m31( 0 ), m32( 0 ), m33( 0 ), m34( 0 ),
            m41( 0 ), m42( 0 ), m43( 0 ), m44( 0 ) {
        }
    };

    struct alignas( 16 ) dbl_matrix {
        union {
            matrix_elements elements;
            double m[ 4 ][ 4 ];
        };

        dbl_matrix( ) : elements( ) { }

        double& operator()( size_t row, size_t col ) { return m[ row ][ col ]; }
        const double& operator()( size_t row, size_t col ) const { return m[ row ][ col ]; }
    };

    struct alignas( 16 ) fmatrix : public dbl_matrix {
        fplane x_plane;
        fplane y_plane;
        fplane z_plane;
        fplane w_plane;

        fmatrix( ) : dbl_matrix( ), x_plane( ), y_plane( ), z_plane( ), w_plane( ) { }
    };

    struct player {
        std::uint64_t player_pawn;
        std::uint64_t player_state;
        std::uint64_t player_mesh;
        std::uint64_t player_root_component;
        sdk::structs::fvector player_component_velocity;

        bool player_is_visible;
        bool player_is_teammate;
        bool player_is_dbno;
        bool player_is_dying;
    };

    struct actor_bounds {
        double min_x, max_x, min_y, max_y;
    };

    struct pickup {
        std::uint64_t pickup_root_component;
        std::uint64_t pickup_item_definition;
        std::string pickup_item_name;
    };

    struct world {
        std::uint64_t uworld;
        std::vector<std::uint64_t> levels;
        std::uint64_t owning_game_instance;
        std::uint64_t local_player;
        std::uint64_t player_controller;
        std::uint64_t player_state;
        std::uint64_t acknowledged_pawn;
        double world_time_seconds;
        float server_world_time;
        std::uint64_t current_weapon;
        float projectile_speed;
        float projectile_gravity;
        sdk::enums::e_fort_weapon_core_animation weapon_core_animation;
        std::uint64_t targeted_fort_pawn;
    };

    struct fguid {
        int a;
        int b;
        int c;
        int d;
    };

    struct f_item_component_data_list {
        std::uint8_t pad[ 0x108 ];
    };

    struct f_fast_array_serializer_item {
        std::int32_t replica_id;
        std::int32_t replica_id_next;
        std::uint8_t pad_08[ 0x4 ];
    };

    struct f_item_entry : f_fast_array_serializer_item {
        std::uint64_t item_definition;
        fguid item_entry_id;
        std::int32_t slot_number;
        f_item_component_data_list item_data;
        tarray<class u_script_struct*> removed_data_types;
        void* parent_object;
    };

    struct f_fort_item_entry : f_item_entry {
        std::int32_t previous_count;
    };
}