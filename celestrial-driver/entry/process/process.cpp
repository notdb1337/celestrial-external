#include <entry/process/process.h>

std::enums::ntstatus process::attach( device::dispatch::request::request_dispatch* request ) {
    if ( !request )
        return std::enums::ntstatus::status_unsuccessful;

    eprocess = memory::get_eprocess( request->image_file_name );
    if ( !eprocess )
        return std::enums::ntstatus::status_unsuccessful;
    request->eprocess = ( std::uint64_t ) eprocess;

    base_address = memory::get_base_address( );
    if ( !base_address )
        return std::enums::ntstatus::status_unsuccessful;
    request->base_address = base_address;

    directory_table_base = memory::pages::scan_pages( );
    if ( !directory_table_base )
        return std::enums::ntstatus::status_unsuccessful;
    request->directory_table_base = directory_table_base;

    return std::enums::ntstatus::status_success;
}

std::enums::ntstatus process::read( device::dispatch::request::request_dispatch* request ) {
    auto min = [ request ] ( std::uint64_t size ) {
        return ( size < ( request->size ) ? ( size ) : ( request->size ) );
        };

    auto allocated_buffer = std::exports::ex_allocate_pool( std::enums::pool_type::non_paged_pool, request->size );
    if ( !allocated_buffer )
        return std::enums::ntstatus::status_unsuccessful;

    std::uint64_t next_page = 0;
    auto physical_address = memory::pages::translate_page( directory_table_base, request->address, next_page );
    if ( !physical_address ) {
        std::exports::ex_free_pool_with_tag( allocated_buffer, 0 );
        return std::enums::ntstatus::status_unsuccessful;
    }

    auto final_size = min( memory::pages::page_size_4kb - ( physical_address & 0xFFF ) );
    auto status = memory::read_physical_address( physical_address, allocated_buffer, final_size );
    if ( status ) {
        std::exports::ex_free_pool_with_tag( allocated_buffer, 0 );
        return std::enums::ntstatus::status_unsuccessful;
    }

    std::exports::rtl_copy_memory( request->buffer, allocated_buffer, request->size );
    std::exports::ex_free_pool_with_tag( allocated_buffer, 0 );
    return status;
}