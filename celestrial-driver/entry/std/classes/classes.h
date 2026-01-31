#pragma once
#include <entry/std/std.h>
#include <entry/std/exports/exports.h>

namespace std::classes {
    template <typename type, std::uint64_t max_size = 1000>
    class vector {
    private:
        type data[ max_size ];
        std::uint64_t size;

    public:
        vector( ) : size( 0 ) { }

        vector( const vector& ) = delete;
        vector& operator=( const vector& ) = delete;

        bool push_back_batch( const type* values, std::uint64_t count ) {
            if ( !values || count == 0 )
                return false;

            if ( size + count > max_size )
                return false;

            std::exports::rtl_copy_memory( &data[ size ], values, count * sizeof( type ) );
            size += count;
            return true;
        }

        bool push_back( const type& value ) {
            if ( size >= max_size )
                return false;

            data[ size++ ] = value;
            return true;
        }

        bool pop_back( ) {
            if ( size == 0 )
                return false;

            --size;
            return true;
        }

        void clear( ) {
            std::exports::rtl_zero_memory( data, sizeof( type ) * size );
            size = 0;
        }

        bool erase( std::uint64_t index ) {
            if ( index >= size )
                return false;
            if ( index < size - 1 )
                std::exports::rtl_move_memory( &data[ index ], &data[ index + 1 ], ( size - index - 1 ) * sizeof( type ) );

            --size;
            return true;
        }

        bool at( std::uint64_t index, type& out_value ) const {
            if ( index >= size )
                return false;

            out_value = data[ index ];
            return true;
        }

        type operator[]( std::uint64_t index ) const {
            if ( index >= size )
                return type{};
            return data[ index ];
        }

        const type* begin( ) const { return data; }
        const type* end( ) const { return data + size; }

        bool reserve( std::uint64_t new_size ) {
            return new_size <= max_size;
        }

        std::uint64_t get_size( ) const { 
            return size;
        }

        bool empty( ) const {
            return size == 0;
        }

        bool full( ) const { 
            return size >= max_size;
        }

        std::uint64_t capacity( ) const {
            return max_size;
        }
    };
}