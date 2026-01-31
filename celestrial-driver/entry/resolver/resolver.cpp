#include <entry/resolver/resolver.h>

bool resolver::setup( ) {
    ntoskrnl_base_address = get_ntoskrnl_base( );
    if ( !ntoskrnl_base_address )
        return false;
    return true;
}

std::uint64_t resolver::mm_get_system_routine_address( const char* system_routine_name ) {
    if ( !ntoskrnl_base_address || !system_routine_name )
        return 0;

    auto dos_header = reinterpret_cast< std::structs::image_dos_header* >( ntoskrnl_base_address );
    if ( dos_header->e_magic != image_dos_signature )
        return 0;

    auto nt_headers = reinterpret_cast< std::structs::image_nt_headers* >( ntoskrnl_base_address + dos_header->e_lfanew );
    if ( nt_headers->magic != image_opt_header || nt_headers->signature != image_nt_signature )
        return 0;

    auto export_directory = reinterpret_cast< std::structs::image_export_directory* >( ntoskrnl_base_address + nt_headers->export_table.virtual_address );
    if ( !export_directory->address_of_functions || !export_directory->address_of_names || !export_directory->address_of_names_ordinals )
        return 0;

    auto names = reinterpret_cast< std::int32_t* > ( ntoskrnl_base_address + export_directory->address_of_names );
    auto functions = reinterpret_cast< std::int32_t* > ( ntoskrnl_base_address + export_directory->address_of_functions );
    auto ordinals = reinterpret_cast< std::int16_t* > ( ntoskrnl_base_address + export_directory->address_of_names_ordinals );

    for ( auto i = 0ul; i < export_directory->number_of_names; i++ ) {
        auto name = ntoskrnl_base_address + names[ i ];
        if ( !name )
            continue;

        auto function = ntoskrnl_base_address + functions[ ordinals[ i ] ];
        if ( !function )
            continue;

        if ( std::crt::strcmp( system_routine_name, reinterpret_cast< char* >( name ) ) == 0 )
            return function;
    }
    return 0;
}

std::uint64_t resolver::rtl_find_exported_routine_by_name( std::uint64_t module_base, const char* function_name ) {
    if ( !module_base || !function_name )
        return 0;

    auto dos_header = reinterpret_cast< std::structs::image_dos_header* >( module_base );
    if ( dos_header->e_magic != image_dos_signature )
        return 0;

    auto nt_headers = reinterpret_cast< std::structs::image_nt_headers* >( module_base + dos_header->e_lfanew );
    if ( nt_headers->magic != image_opt_header || nt_headers->signature != image_nt_signature )
        return 0;

    auto export_directory = reinterpret_cast< std::structs::image_export_directory* >( module_base + nt_headers->export_table.virtual_address );
    if ( !export_directory->address_of_functions || !export_directory->address_of_names || !export_directory->address_of_names_ordinals )
        return 0;

    auto names = reinterpret_cast< std::int32_t* > ( module_base + export_directory->address_of_names );
    auto functions = reinterpret_cast< std::int32_t* > ( module_base + export_directory->address_of_functions );
    auto ordinals = reinterpret_cast< std::int16_t* > ( module_base + export_directory->address_of_names_ordinals );

    for ( auto i = 0ul; i < export_directory->number_of_names; ++i ) {
        auto name = module_base + names[ i ];
        if ( !name )
            continue;

        auto function = module_base + functions[ ordinals[ i ] ];
        if ( !function )
            continue;

        if ( std::crt::strcmp( function_name, reinterpret_cast< char* >( name ) ) == 0 )
            return function;
    }

    return 0;
}