#include <entry/mouse/mouse.h>

bool mouse::setup( std::structs::mouse_object* current_mouse_object ) {
    std::structs::unicode_string mouclass;
    std::exports::rtl_init_unicode_string( &mouclass, encrypt( L"\\Driver\\MouClass" ) );
    if ( !mouclass.buffer )
        return false;

    std::structs::driver_object* mouclass_object = nullptr;
    auto status = std::exports::ob_reference_object_by_name( &mouclass, std::enums::object_attributes::obj_case_insensitive, 0, 0, std::exports::io_driver_object_type, 0, 0, ( void** ) &mouclass_object );
    if ( status )
        return false;

    std::structs::unicode_string mouhid;
    std::exports::rtl_init_unicode_string( &mouhid, encrypt( L"\\Driver\\MouHID" ) );
    if ( !mouhid.buffer )
        return false;

    std::structs::driver_object* mouhid_object = nullptr;
    status = std::exports::ob_reference_object_by_name( &mouhid, std::enums::object_attributes::obj_case_insensitive, 0, 0, std::exports::io_driver_object_type, 0, 0, ( void** ) &mouhid_object );
    if ( status )
        return false;

    auto mouhid_device_object = mouhid_object->device_object;
    while ( mouhid_device_object && !current_mouse_object->service_callback ) {
        auto mouclass_device_object = mouclass_object->device_object;
        while ( mouclass_device_object && !current_mouse_object->service_callback ) {
            if ( !mouclass_device_object->next_device && !current_mouse_object->mouse_device )
                current_mouse_object->mouse_device = mouclass_device_object;

            auto device_object_extension = ( std::uint64_t* ) mouhid_device_object->device_extension;
            auto device_object_extension_size = ( ( std::uint64_t ) mouhid_device_object->device_object_extension - ( std::uint64_t ) mouhid_device_object->device_extension ) / 4;
            for ( std::uint64_t i = 0; i < device_object_extension_size; i++ ) {
                if ( device_object_extension[ i ] == ( std::uint64_t ) mouclass_device_object && device_object_extension[ i + 1 ] > ( std::uint64_t ) mouclass_object ) {
                    current_mouse_object->service_callback = ( std::structs::mouse_class_service_callback ) ( device_object_extension[ i + 1 ] );
                    break;
                }
            }

            mouclass_device_object = mouclass_device_object->next_device;
        }
        mouhid_device_object = mouhid_device_object->attached_device;
    }

    if ( !current_mouse_object->mouse_device ) {
        auto target_device_object = mouclass_object->device_object;
        while ( target_device_object ) {
            if ( !target_device_object->next_device ) {
                current_mouse_object->mouse_device = target_device_object;
                break;
            }
            target_device_object = target_device_object->next_device;
        }
    }

    std::exports::obf_dereference_object( mouclass_object );
    std::exports::obf_dereference_object( mouhid_object );
    return true;
}

std::enums::ntstatus mouse::mouse_input( device::dispatch::request::request_dispatch* request ) {
    if ( !mouse_object.service_callback || !mouse_object.mouse_device )
        return std::enums::ntstatus::status_unsuccessful;

    auto request_input_data = request->input_data;
    std::structs::mouse_input_data input_data;
    input_data.last_x = request_input_data.x;
    input_data.last_y = request_input_data.y;
    input_data.button_flags = request_input_data.button_flags;

    std::uint8_t irql;

    std::uint32_t ret;
    irql = std::exports::kf_raise_irql( std::enums::irp_level::dispatch_level );
    mouse_object.service_callback( mouse_object.mouse_device, &input_data, ( std::structs::mouse_input_data* ) &input_data + 1, &ret );
    std::exports::ke_lower_irql( irql );

    return std::enums::ntstatus::status_success;
}