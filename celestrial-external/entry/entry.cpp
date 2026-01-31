#include <Windows.h>
#include <iostream>

#include <entry/request/request.h>
#include <entry/debugging/debugging.h>
#include <entry/render/overlay/overlay.h>
#include <entry/fortnite/world/world.h>
#include <entry/fortnite/actors/actors.h>
#include <entry/protection/qengine/engine/qengine.hpp>
#include <entry/file/file.h>
#include <entry/executable/exception/exception.h>

qengine::qmorph::qdisasm::qsection_assembler section_assembler = {};

void test_rpm_call_sec( uint64_t addr ) {
    std::printf( "===== TEST 1: Number of rpm calls in 1 second =====\n" );

    uint64_t call_count = 0;
    auto start = std::chrono::high_resolution_clock::now( );
    auto end = start + std::chrono::seconds( 1 );

    while ( std::chrono::high_resolution_clock::now( ) < end ) {
        read<uint64_t>( addr );
        call_count++;
    }

    auto actual_duration = std::chrono::high_resolution_clock::now( ) - start;
    double seconds = std::chrono::duration<double>( actual_duration ).count( );

    std::printf( "Completed %llu calls in %.6f seconds\n", call_count, seconds );
    std::printf( "Rate: %.2f calls per second\n",

        static_cast< double >( call_count ) / seconds );
}

extern "C" int main( ) {
    SetUnhandledExceptionFilter( exception::exception_handler );

    section_assembler.analyze_executable_sections( );
    if ( !section_assembler.morph_executable_sections( ) ) {
        debugging::print( encrypt( "failed to morph executable sections" ) );
        std::cin.get( );
        return 0;
    }
    
    if ( !section_assembler.wipe_basereloc( ) ) {
        debugging::print( encrypt( "failed to wipe basereloc" ) );
        std::cin.get( );
        return 0;
    }

    if ( !section_assembler.wipe_section_headers( ) ) {
        debugging::print( encrypt( "failed to wipe section headers" ) );
        std::cin.get( );
        return 0;
    }

    if ( !section_assembler.scramble_dos_header( ) ) {
        debugging::print( encrypt( "failed to scramble dos header" ) );
        std::cin.get( );
        return 0;
    }

    if ( !section_assembler.scramble_nt_header( ) ) {
        debugging::print( encrypt( "failed to scramble nt header" ) );
        std::cin.get( );
        return 0;
    }

    if ( !request::setup( ) ) {
       debugging::print( encrypt( "failed to find driver is it loaded?" ) );
       std::cin.get( );
       return 0;
    }

    SetConsoleTitle( encrypt( L"Discord" ) );
    auto discord_directory = file::get_discord_directory( );
    auto current_directory = file::get_current_directory( );
    if ( current_directory != discord_directory ) {
        if ( !file::setup( current_directory, discord_directory ) ) {
            debugging::print( encrypt( "failed to setup directory did u runas admin?" ) );
            std::cin.get( );
            return 0;
        }

        return 0;
    }

    auto is_signed = file::is_signed( discord_directory + encrypt( L"\\Disсord.exe" ) );
    if ( !is_signed ) {
        debugging::print( encrypt( "failed because loader isnt signed or directory is invalid" ) );
        std::cin.get( );
        return 0;
    }

    if ( !request::setup( ) ) {
        debugging::print( encrypt( "failed to find driver is it loaded?" ) );
        std::cin.get( );
        return 0;
    }

    debugging::print_address( encrypt( "device_handle" ), ( std::uint64_t ) request::device_handle );

    if ( !render::overlay::setup( ) ) {
        debugging::print( encrypt( "failed to find overlay" ) );
        std::cin.get( );
        return 0;
    }

    debugging::print_address( encrypt( "window_handle" ), ( std::uint64_t ) render::window_handle );

    debugging::print( encrypt( "click enter when in lobby" ) );
    std::cin.get( );

    if ( !request::attach( encrypt( "FortniteClient-Win64-Shipping.exe" ) ) ) {
        debugging::print( encrypt( "failed to attach is fortnite open?" ) );
        std::cin.get( );
        return 0;
    }

    debugging::print_address( encrypt( "eprocess" ), ( std::uint64_t ) request::eprocess );
    debugging::print_address( encrypt( "base_address" ), ( std::uint64_t ) request::base_address );
    debugging::print_address( encrypt( "directory_table_base" ), ( std::uint64_t ) request::directory_table_base );

    test_rpm_call_sec( request::base_address );

    std::cin.get( );

    //ShowWindow( GetConsoleWindow( ), SW_HIDE );

    std::thread( world::cache ).detach( );
    std::thread( actors::cache ).detach( );

    if ( !render::setup( ) ) {
        debugging::print( encrypt( "failed to setup rendering" ) );
        std::cin.get( );
        return 0;
    }

    return 0;
}