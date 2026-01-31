#include <entry/device/dispatch/dispatch.h>

std::enums::ntstatus device::dispatch::dispatch_handler( std::structs::device_object* device_object, std::structs::irp* irp ) {
    auto stack = irp->tail.overlay.current_stack_location;
    if ( !stack ) {
        irp->io_status.status = std::enums::ntstatus::status_unsuccessful;
        irp->io_status.information = 0;
        std::exports::iof_complete_request( irp, 0 );
        return irp->io_status.status;
    }

    auto status = std::enums::ntstatus::status_unsuccessful;
    auto infomation = 0;
    switch ( stack->major_function ) {
    case std::enums::irp_major::irp_mj_create:
    case std::enums::irp_major::irp_mj_close:
        status = std::enums::ntstatus::status_success;
        break;
    case std::enums::irp_major::irp_mj_cleanup:
        status = std::enums::ntstatus::status_success;
        break;
    case std::enums::irp_major::irp_mj_device_control: {
        auto system_buffer = reinterpret_cast< request::request_dispatch* >( irp->associated_irp.system_buffer );
        if ( !system_buffer ) {
            status = std::enums::ntstatus::status_unsuccessful;
            break;
        }

        switch ( system_buffer->type ) {
        case request::request_type::attach:
            status = process::attach( system_buffer );
            infomation = sizeof( request::request_dispatch );
            break;
        case request::request_type::read_physical_address:
            status = process::read( system_buffer );
            infomation = sizeof( request::request_dispatch );
            break;
        case request::request_type::mouse_input:
            status = mouse::mouse_input( system_buffer );
            infomation = sizeof( request::request_dispatch );
            break;
        default:
            status = std::enums::ntstatus::status_unsuccessful;
            break;
        }

        break;
    }
    default:
        status = std::enums::ntstatus::status_unsuccessful;
        break;
    }

    irp->io_status.status = status;
    irp->io_status.information = infomation;
    std::exports::iof_complete_request( irp, 0 );
    return status;
}