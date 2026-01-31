#include <entry/ntoskrnl/ntoskrnl.h>

std::uint64_t ntoskrnl::get_module_address( const char* module_name ) {
    if ( !module_name || !std::exports::ps_loaded_module_list )
        return 0;

    auto to_string = [ ] ( const std::uint16_t* wstr, char* buffer, std::uint64_t size ) -> bool {
        if ( !wstr || !buffer || size == 0 )
            return false;

        auto len = std::crt::wcslen( wstr );
        if ( len + 1 > size )
            return false;

        for ( auto i = 0ull; i < len; i++ )
            buffer[ i ] = ( char )( wstr[ i ] & 0xFF );

        buffer[ len ] = '\0';
        return true;
        };

    auto list = reinterpret_cast< std::uint8_t* >( std::exports::ps_loaded_module_list );
    auto current = *reinterpret_cast< std::uint8_t** >( list + offsets::in_load_order_links );

    char name_buffer[ 256 ];

    while ( current != list ) {
        auto entry_base = current - offsets::in_load_order_links;
        const auto buffer = *reinterpret_cast< const std::uint16_t** >( entry_base + offsets::base_dll_name );

        if ( !to_string( buffer, name_buffer, sizeof( name_buffer ) ) ) {
            current = *reinterpret_cast< std::uint8_t** >( current + offsets::in_load_order_links );
            continue;
        }

        if ( std::crt::stricmp( name_buffer, module_name ) == 0 )
            return reinterpret_cast< std::uint64_t >( *reinterpret_cast< void** >( entry_base + offsets::dll_base ) );

        current = *reinterpret_cast< std::uint8_t** >( current + offsets::in_load_order_links );
    }

    return 0;
}

std::uint64_t ntoskrnl::get_size( std::uint64_t address ) {
    auto dos_header = ( std::structs::image_dos_header* )address;
    if ( dos_header->e_magic != image_dos_signature )
        return 0;

    auto nt_headers = ( std::structs::image_nt_headers64* )( address + dos_header->e_lfanew );
    if ( nt_headers->signature != image_nt_signature )
        return 0;

    return nt_headers->optional_header.size_of_image;
}

bool ntoskrnl::check_pattern( const char* data, const char* pattern, const char* mask ) {
    auto len = std::crt::strlen( mask );

    for ( auto i = 0ull; i < len; i++ ) {
        if ( data[ i ] == pattern[ i ] || mask[ i ] == '?' )
            continue;
        else
            return false;
    }

    return true;
}

std::uint64_t ntoskrnl::find_pattern( std::uint64_t address, std::uint32_t size, const char* pattern, const char* mask ) {
    size -= ( std::uint32_t )std::crt::strlen( mask );

    for ( auto i = 0ul; i < size; i++ ) {
        if ( check_pattern( ( const char* )address + i, pattern, mask ) )
            return address + i;
    }

    return 0;
}

std::uint64_t ntoskrnl::find_pattern_image( std::uint64_t address, const char* pattern, const char* mask ) {
    auto dos_header = ( std::structs::image_dos_header* )address;
    if ( dos_header->e_magic != image_dos_signature )
        return 0;

    auto nt_headers = ( std::structs::image_nt_headers64* )( address + dos_header->e_lfanew );
    if ( nt_headers->signature != image_nt_signature )
        return 0;

    auto section = image_first_section( nt_headers );

    for ( auto i = 0; i < nt_headers->file_header.number_of_sections; i++ ) {
        auto p = &section[ i ];
        if ( std::crt::strstr( ( const char* )p->name, encrypt( ".text" ) ) || 'EGAP' == *reinterpret_cast< std::int32_t* >( p->name ) ) {
            auto res = find_pattern( address + p->virtual_address, p->misc.virtual_size, pattern, mask );
            if ( res ) 
                return res;
        }
    }

    return 0;
}
