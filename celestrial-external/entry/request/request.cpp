#include <entry/request/request.h>

bool request::setup( ) {
    device_handle = CreateFileA(
        encrypt( "\\\\.\\WinXos" ),
        GENERIC_READ | GENERIC_WRITE,
        FILE_SHARE_READ | FILE_SHARE_WRITE,
        nullptr,
        OPEN_EXISTING,
        0,
        nullptr
    );

    if ( !device_handle || device_handle == INVALID_HANDLE_VALUE )
        return false;
    return true;
}

bool request::attach( const char* image_file_name ) {
    if ( !image_file_name )
        return false;

    request_dispatch request = { };
    request.type = request_type::attach;
    request.image_file_name = image_file_name;

    IO_STATUS_BLOCK block;
    direct_device_control( device_handle, nullptr, nullptr, nullptr, &block, 0, &request, sizeof( request ), &request, sizeof( request ) );
    if ( !request.eprocess || !request.base_address || !request.directory_table_base )
        return false;

    eprocess = request.eprocess;
    base_address = request.base_address;
    directory_table_base = request.directory_table_base;
    return true;
}

void request::read_physical_address( std::uint64_t address, void* buffer, std::uint64_t size ) {
    request_dispatch request = { };
    request.type = request_type::read_physical_address;
    request.address = address;
    request.buffer = buffer;
    request.size = size;

    IO_STATUS_BLOCK block;
    direct_device_control( device_handle, nullptr, nullptr, nullptr, &block, 0, &request, sizeof( request ), &request, sizeof( request ) );
}

void request::mouse_input( mouse_input_data input_data ) {
    request_dispatch request = { };
    request.type = request_type::mouse_input;
    request.input_data = input_data;

    IO_STATUS_BLOCK block;
    direct_device_control( device_handle, nullptr, nullptr, nullptr, &block, 0, &request, sizeof( request ), &request, sizeof( request ) );
}