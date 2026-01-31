#include <entry/debugging/debugging.h>

void debugging::print( std::string message ) {
    auto now = std::chrono::system_clock::now( );
    auto ms = std::chrono::duration_cast< std::chrono::milliseconds >( now.time_since_epoch( ) ) % 1000;

    auto now_c = std::chrono::system_clock::to_time_t( now );
    std::tm local_tm;
    localtime_s( &local_tm, &now_c );

    std::ostringstream timestamp;
    timestamp << encrypt( "[" ) << std::setfill( '0' ) << std::setw( 3 ) << ms.count( )
        << encrypt( "::" ) << std::setw( 2 ) << local_tm.tm_sec
        << encrypt( "::" ) << std::setw( 2 ) << local_tm.tm_hour
        << encrypt( " " ) << std::setw( 2 ) << local_tm.tm_mday
        << encrypt( "::" ) << std::setw( 2 ) << local_tm.tm_mon + 1
        << encrypt( "::" ) << std::setw( 4 ) << local_tm.tm_year + 1900 << "] ";

    std::cout << timestamp.str( ) << message << std::endl;
}

void debugging::print_address( std::string message, std::uint64_t address ) {
    auto now = std::chrono::system_clock::now( );
    auto ms = std::chrono::duration_cast< std::chrono::milliseconds >( now.time_since_epoch( ) ) % 1000;

    auto now_c = std::chrono::system_clock::to_time_t( now );
    std::tm local_tm;
    localtime_s( &local_tm, &now_c );

    std::ostringstream timestamp;
    timestamp << encrypt( "[" ) << std::setfill( '0' ) << std::setw( 3 ) << ms.count( )
        << encrypt( "::" ) << std::setw( 2 ) << local_tm.tm_sec
        << encrypt( "::" ) << std::setw( 2 ) << local_tm.tm_hour
        << encrypt( " " ) << std::setw( 2 ) << local_tm.tm_mday
        << encrypt( "::" ) << std::setw( 2 ) << local_tm.tm_mon + 1
        << encrypt( "::" ) << std::setw( 4 ) << local_tm.tm_year + 1900 << encrypt( "] " );

    std::ostringstream address_string;
    address_string << encrypt( "0x" ) << std::hex << address;

    std::cout << timestamp.str( ) << message
        << encrypt( " -> " ) << address_string.str( )
        << encrypt( " (" ) << std::dec << address << ")" << std::endl;
}