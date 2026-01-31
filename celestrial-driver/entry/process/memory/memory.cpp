#include <entry/process/memory/memory.h>

std::structs::eprocess* process::memory::get_eprocess( const char* file_name ) {
    if ( !file_name || !std::exports::ps_initial_system_process )
        return nullptr;

    auto wide_file_name = to_wide( file_name );
    if ( !wide_file_name )
        return nullptr;

    auto list_head = reinterpret_cast< std::structs::list_entry* >( reinterpret_cast< std::uint8_t* >( std::exports::ps_initial_system_process ) + offsets::active_process_links );
    auto current_entry = list_head->flink;
    while ( current_entry != list_head ) {
        auto current_eprocess = reinterpret_cast< std::structs::eprocess* >( reinterpret_cast< std::uint8_t* >( current_entry ) - offsets::active_process_links );
        if ( !current_eprocess )
            return nullptr;

        auto current_image_file_pointer = *reinterpret_cast< void** >( reinterpret_cast< std::uint8_t* >( current_eprocess ) + offsets::image_file_pointer );
        if ( !current_image_file_pointer ) {
            current_entry = current_entry->flink;
            continue;
        }

        auto current_file_name = reinterpret_cast< std::structs::unicode_string* >( reinterpret_cast< std::uint8_t* >( current_image_file_pointer ) + offsets::file_name );
        if ( !current_file_name || !current_file_name->buffer ) {
            current_entry = current_entry->flink;
            continue;
        }

        if ( std::crt::wcsstr( current_file_name->buffer, wide_file_name ) )
            return current_eprocess;

        current_entry = current_entry->flink;
    }

    return nullptr;
}

std::uint64_t process::memory::get_base_address( ) {
    if ( !process::eprocess )
        return 0;

    return *reinterpret_cast< std::uint64_t* >( reinterpret_cast< std::uint8_t* >( process::eprocess ) + offsets::section_base_address );
}

std::enums::ntstatus process::memory::read_physical_address( std::uint64_t physical_address, void* buffer, std::uint64_t size ) {
    std::structs::mm_copy_address source_address{ };
    source_address.physical_address.quad_part = physical_address;

    std::uint64_t number_of_bytes = 0;
    return std::exports::mm_copy_memory( buffer, source_address, size, mm_copy_physical, &number_of_bytes );
}