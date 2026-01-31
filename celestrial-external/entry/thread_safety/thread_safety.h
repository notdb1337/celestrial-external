#pragma once
#include <atomic>
#include <utility>

template<typename type>
class thread_safety {
private:
    alignas( 64 ) type buffer_1;
    alignas( 64 ) type buffer_2;

    type* write_buffer = &buffer_1;
    std::atomic<type*> read_buffer{ &buffer_2 };

    std::atomic_flag lock_flag = ATOMIC_FLAG_INIT;

    void lock( ) {
        while ( lock_flag.test_and_set( std::memory_order_acquire ) );
    }

    void unlock( ) {
        lock_flag.clear( std::memory_order_release );
    }

public:
    thread_safety( ) = default;
    thread_safety( const thread_safety& ) = delete;
    thread_safety& operator=( const thread_safety& ) = delete;

    template<typename T>
    void write( T&& new_data ) {
        lock( );
        *write_buffer = std::forward<T>( new_data );
        read_buffer.store( write_buffer, std::memory_order_release );
        write_buffer = ( write_buffer == &buffer_1 ) ? &buffer_2 : &buffer_1;
        unlock( );
    }

    const type& read( ) const {
        type* ptr = read_buffer.load( std::memory_order_acquire );
        return *ptr;
    }
};