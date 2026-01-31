#pragma once
#include <entry/std/std.h>

namespace std::structs {
    struct image_dos_header {
        std::int16_t e_magic;
        std::int16_t e_cblp;
        std::int16_t e_cp;
        std::int16_t e_crlc;
        std::int16_t e_cparhdr;
        std::int16_t e_minalloc;
        std::int16_t e_maxalloc;
        std::int16_t e_ss;
        std::int16_t e_sp;
        std::int16_t e_csum;
        std::int16_t e_ip;
        std::int16_t e_cs;
        std::int16_t e_lfarlc;
        std::int16_t e_ovno;
        std::int16_t e_res0[ 0x4 ];
        std::int16_t e_oemid;
        std::int16_t e_oeminfo;
        std::int16_t e_res1[ 0xa ];
        std::int32_t e_lfanew;
    };

    struct image_data_directory {
        std::uint32_t virtual_address;
        std::uint32_t size;
    };

    struct image_nt_headers {
        std::int32_t signature;
        std::int16_t machine;
        std::int16_t number_of_sections;
        std::int32_t time_date_stamp;
        std::int32_t pointer_to_symbol_table;
        std::int32_t number_of_symbols;
        std::int16_t size_of_optional_header;
        std::int16_t characteristics;

        std::int16_t magic;
        std::int8_t major_linker_version;
        std::int8_t minor_linker_version;
        std::int32_t size_of_code;
        std::int32_t size_of_initialized_data;
        std::int32_t size_of_uninitialized_data;
        std::int32_t address_of_entry_point;
        std::int32_t base_of_code;
        std::uint64_t image_base;
        std::int32_t section_alignment;
        std::int32_t file_alignment;
        std::int16_t major_operating_system_version;
        std::int16_t minor_operating_system_version;
        std::int16_t major_image_version;
        std::int16_t minor_image_version;
        std::int16_t major_subsystem_version;
        std::int16_t minor_subsystem_version;
        std::int32_t win32_version_value;
        std::int32_t size_of_image;
        std::int32_t size_of_headers;
        std::int32_t check_sum;
        std::int16_t subsystem;
        std::int16_t dll_characteristics;
        std::uint64_t size_of_stack_reserve;
        std::uint64_t size_of_stack_commit;
        std::uint64_t size_of_heap_reserve;
        std::uint64_t size_of_heap_commit;
        std::int32_t loader_flags;
        std::int32_t number_of_rva_and_sizes;

        image_data_directory export_table;
        image_data_directory import_table;
        image_data_directory resource_table;
        image_data_directory exception_table;
        image_data_directory certificate_table;
        image_data_directory base_relocation_table;
        image_data_directory debug;
        image_data_directory architecture;
        image_data_directory global_ptr;
        image_data_directory tls_table;
        image_data_directory load_config_table;
        image_data_directory bound_import;
        image_data_directory iat;
        image_data_directory delay_import_descriptor;
        image_data_directory clr_runtime_header;
        image_data_directory reserved;
    };

    struct image_export_directory {
        std::int32_t characteristics;
        std::int32_t time_date_stamp;
        std::int16_t major_version;
        std::int16_t minor_version;
        std::int32_t name;
        std::int32_t base;
        std::int32_t number_of_functions;
        std::int32_t number_of_names;
        std::int32_t address_of_functions;
        std::int32_t address_of_names;
        std::int32_t address_of_names_ordinals;
    };

    struct unicode_string {
        std::uint16_t length;
        std::uint16_t maximum_length;
        std::uint16_t* buffer;
    };

    struct device_object;
    struct driver_object {
        std::int16_t type;
        std::int16_t size;
        device_object* device_object;
        std::uint32_t flags;
        void* driver_start;
        std::uint32_t driver_size;
        void* driver_section;
        void* driver_extension;
        unicode_string driver_name;
        unicode_string* hardware_database;
        void* fast_io_dispatch;
        void* driver_init;
        void* driver_start_io;
        void* driver_unload;
        void* major_function[ 28 ];
    };

    struct security_descriptor_t {
        std::uint8_t revision;
        std::uint8_t sbz1;
        std::uint16_t control;
        void* owner;
        void* group;
        void* sacl;
        void* dacl;
    };

    struct object_attributes {
        std::uint32_t length;
        void* root_directory;
        unicode_string* object_name;
        std::uint32_t attributes;
        security_descriptor_t* security_descriptor;
        void* security_quality_of_service;
    };

    struct list_entry {
        list_entry* flink;
        list_entry* blink;
    };

    struct single_list_entry {
        single_list_entry* next;
    };

    struct dispatcher_header {
        union {
            volatile std::int32_t lock;
            std::int32_t lock_nv;
            struct {
                std::uint8_t type;
                std::uint8_t signalling;
                std::uint8_t size;
                std::uint8_t reserved1;
            };
            struct {
                std::uint8_t timer_type;
                union {
                    std::uint8_t timer_control_flags;
                    struct {
                        std::uint8_t absolute : 1;
                        std::uint8_t wake : 1;
                        std::uint8_t encoded_tolerable_delay : 6;
                    };
                };
                std::uint8_t hand;
                union {
                    std::uint8_t timer_misc_flags;
                    struct {
                        std::uint8_t index : 1;
                        std::uint8_t processor : 5;
                        std::uint8_t inserted : 1;
                        volatile std::uint8_t expired : 1;
                    };
                };
            };
            struct {
                std::uint8_t timer2_type;
                union {
                    std::uint8_t timer2_flags;
                    struct {
                        std::uint8_t timer2_inserted : 1;
                        std::uint8_t timer2_expiring : 1;
                        std::uint8_t timer2_cancel_pending : 1;
                        std::uint8_t timer2_set_pending : 1;
                        std::uint8_t timer2_running : 1;
                        std::uint8_t timer2_disabled : 1;
                        std::uint8_t timer2_reserved_flags : 2;
                    };
                };
                std::uint8_t timer2_component_id;
                std::uint8_t timer2_relative_id;
            };
            struct {
                std::uint8_t queue_type;
                union {
                    std::uint8_t queue_control_flags;
                    struct {
                        std::uint8_t abandoned : 1;
                        std::uint8_t disable_increment : 1;
                        std::uint8_t queue_reserved_control_flags : 6;
                    };
                };
                std::uint8_t queue_size;
                std::uint8_t queue_reserved;
            };
            struct {
                std::uint8_t thread_type;
                std::uint8_t thread_reserved;
                union {
                    std::uint8_t thread_control_flags;
                    struct {
                        std::uint8_t cycle_profiling : 1;
                        std::uint8_t counter_profiling : 1;
                        std::uint8_t group_scheduling : 1;
                        std::uint8_t affinity_set : 1;
                        std::uint8_t tagged : 1;
                        std::uint8_t energy_profiling : 1;
                        std::uint8_t scheduler_assist : 1;
                        std::uint8_t instrumented : 1;
                    };
                };
                std::uint8_t debug_active;
            };
            struct {
                std::uint8_t mutant_type;
                std::uint8_t mutant_size;
                std::uint8_t dpc_active;
                std::uint8_t mutant_reserved;
            };
        };
        std::int32_t signal_state;
        list_entry* wait_list_head;
    };

    struct device_object {
        std::int16_t type;
        std::uint16_t size;
        std::int32_t reference_count;
        struct driver_object* driver_object;
        device_object* next_device;
        device_object* attached_device;
        void* current_irp;
        void* timer_queue;
        std::uint32_t flags;
        std::uint32_t characteristics;
        void* vpb;
        void* device_extension;
        std::enums::device_type device_type;
        std::uint8_t stack_size;
        union {
            struct {
                std::uint16_t pending_returned;
                std::uint16_t padding;
            } list_entry;
            void* wait_list_entry;
        } queue;
        std::uint32_t align_requirement;
        void* device_queue;
        void* dpc;
        std::uint32_t active_threads;
        void* security_descriptor;
        void* device_lock;
        std::uint16_t sector_size;
        std::uint16_t spare1;
        void* device_object_extension;
        void* reserved;
    };

    struct io_status_block {
        union {
            std::enums::ntstatus status;
            void* pointer;
        };
        std::uint32_t information;
    };

    union large_integer {
        struct {
            std::uint32_t low_part;
            std::int32_t high_part;
        };
        struct {
            std::uint32_t low_part;
            std::int32_t high_part;
        } u;
        std::int64_t quad_part;
    };

    struct system_power_state_context {
        union {
            struct {
                std::uint32_t reserved1 : 8;
                std::uint32_t target_system_state : 4;
                std::uint32_t effective_system_state : 4;
                std::uint32_t current_system_state : 4;
                std::uint32_t ignore_hibernation_path : 1;
                std::uint32_t pseudo_transition : 1;
                std::uint32_t kernel_soft_reboot : 1;
                std::uint32_t directed_drips_transition : 1;
                std::uint32_t reserved2 : 8;
            };
            std::uint32_t context_as_ulong;
        };
    };

    union power_state {
        enum system_power_state system_state;
        enum device_power_state device_state;
    };

    struct kdevice_queue_entry {
        struct list_entry device_list_entry;
        std::uint32_t sort_key;
        std::uint8_t inserted;
    };

    struct io_stack_location {
        std::uint8_t major_function;
        std::uint8_t minor_function;
        std::uint8_t flags;
        std::uint8_t control;
        union {
            struct {
                struct io_security_context* security_context;
                std::uint32_t options;
                std::uint16_t file_attributes;
                std::uint16_t share_access;
                std::uint32_t ea_length;
            } create;
            struct {
                struct io_security_context* security_context;
                std::uint32_t options;
                std::uint16_t reserved;
                std::uint16_t share_access;
                struct named_pipe_create_parameters* parameters;
            } create_pipe;
            struct {
                struct io_security_context* security_context;
                std::uint32_t options;
                std::uint16_t reserved;
                std::uint16_t share_access;
                struct mailslot_create_parameters* parameters;
            } create_mailslot;
            struct {
                std::uint32_t length;
                std::uint32_t key;
                std::uint32_t flags;
                union large_integer byte_offset;
            } read;
            struct {
                std::uint32_t length;
                std::uint32_t key;
                std::uint32_t flags;
                union large_integer byte_offset;
            } write;
            struct {
                std::uint32_t length;
                struct unicode_string* file_name;
                std::uint32_t file_information_class;
                std::uint32_t file_index;
            } query_directory;
            struct {
                std::uint32_t length;
                std::uint32_t completion_filter;
            } notify_directory;
            struct {
                std::uint32_t length;
                std::uint32_t completion_filter;
                std::uint32_t directory_notify_information_class;
            } notify_directory_ex;
            struct {
                std::uint32_t length;
                std::uint32_t file_information_class;
            } query_file;
            struct {
                std::uint32_t length;
                std::uint32_t file_information_class;
                struct file_object* file_object;
                union {
                    struct {
                        std::uint8_t replace_if_exists;
                        std::uint8_t advance_only;
                    };
                    std::uint32_t cluster_count;
                    void* delete_handle;
                };
            } set_file;
            struct {
                std::uint32_t length;
                void* ea_list;
                std::uint32_t ea_list_length;
                std::uint32_t ea_index;
            } query_ea;
            struct {
                std::uint32_t length;
            } set_ea;
            struct {
                std::uint32_t length;
                std::uint32_t fs_information_class;
            } query_volume;
            struct {
                std::uint32_t length;
                std::uint32_t fs_information_class;
            } set_volume;
            struct {
                std::uint32_t output_buffer_length;
                std::uint32_t input_buffer_length;
                std::uint32_t fs_control_code;
                void* type3_input_buffer;
            } file_system_control;
            struct {
                union large_integer* length;
                std::uint32_t key;
                union large_integer byte_offset;
            } lock_control;
            struct {
                std::uint32_t output_buffer_length;
                std::uint32_t input_buffer_length;
                std::uint32_t io_control_code;
                void* type3_input_buffer;
            } device_io_control;
            struct {
                std::uint32_t security_information;
                std::uint32_t length;
            } query_security;
            struct {
                std::uint32_t security_information;
                void* security_descriptor;
            } set_security;
            struct {
                struct vpb* vpb;
                struct device_object* device_object;
            } mount_volume;
            struct {
                struct vpb* vpb;
                struct device_object* device_object;
            } verify_volume;
            struct {
                struct scsi_request_block* srb;
            } scsi;
            struct {
                std::uint32_t length;
                void* start_sid;
                struct file_get_quota_information* sid_list;
                std::uint32_t sid_list_length;
            } query_quota;
            struct {
                std::uint32_t length;
            } set_quota;
            struct {
                std::uint32_t type;
            } query_device_relations;
            struct {
                struct guid* interface_type;
                std::uint16_t size;
                std::uint16_t version;
                struct interface* interface;
                void* interface_specific_data;
            } query_interface;
            struct {
                struct device_capabilities* capabilities;
            } device_capabilities;
            struct {
                struct io_resource_requirements_list* io_resource_requirement_list;
            } filter_resource_requirements;
            struct {
                std::uint32_t which_space;
                void* buffer;
                std::uint32_t offset;
                std::uint32_t length;
            } read_write_config;
            struct {
                std::uint8_t lock;
            } set_lock;
            struct {
                std::uint32_t id_type;
            } query_id;
            struct {
                std::uint32_t device_text_type;
                std::uint32_t locale_id;
            } query_device_text;
            struct {
                std::uint8_t in_path;
                std::uint8_t reserved[ 3 ];
                std::uint32_t type;
            } usage_notification;
            struct {
                std::uint32_t power_state;
            } wait_wake;
            struct {
                struct power_sequence* power_sequence;
            } power_sequence;
            struct {
                union {
                    std::uint32_t system_context;
                    struct system_power_state_context system_power_state_context;
                };
                std::uint32_t type;
                union power_state state;
                std::uint32_t shutdown_type;
            } power;
            struct {
                struct cm_resource_list* allocated_resources;
                struct cm_resource_list* allocated_resources_translated;
            } start_device;
            struct {
                std::uint64_t provider_id;
                void* data_path;
                std::uint32_t buffer_size;
                void* buffer;
            } wmi;
            struct {
                void* argument1;
                void* argument2;
                void* argument3;
                void* argument4;
            } others;
        } parameters;
        struct device_object* device_object;
        struct file_object* file_object;
        std::int32_t( *completion_routine )( struct device_object* arg1, struct irp* arg2, void* arg3 );
        void* context;
    };

    struct kapc {
        std::uint8_t type;
        std::uint8_t spare_byte0;
        std::uint8_t size;
        std::uint8_t spare_byte1;
        std::uint32_t spare_long0;
        struct kthread* thread;
        struct list_entry apc_list_entry;
        void* reserved[ 3 ];
        void* normal_context;
        void* system_argument1;
        void* system_argument2;
        std::int8_t apc_state_index;
        std::int8_t apc_mode;
        std::uint8_t inserted;
    };

    struct irp {
        std::int16_t type;
        std::uint16_t size;
        std::uint16_t allocation_processor_number;
        std::uint16_t reserved;
        struct mdl* mdl_address;
        std::uint32_t flags;
        union {
            struct irp* master_irp;
            std::int32_t irp_count;
            void* system_buffer;
        } associated_irp;
        struct list_entry thread_list_entry;
        struct io_status_block io_status;
        std::int8_t requestor_mode;
        std::uint8_t pending_returned;
        std::int8_t stack_count;
        std::int8_t current_location;
        std::uint8_t cancel;
        std::uint8_t cancel_irql;
        std::int8_t apc_environment;
        std::uint8_t allocation_flags;
        struct io_status_block* user_iosb;
        struct kevent* user_event;
        union {
            struct {
                union {
                    void ( *user_apc_routine )( void* arg1, struct io_status_block* arg2, std::uint32_t arg3 );
                    void* issuing_process;
                };
                void* user_apc_context;
            } asynchronous_parameters;
            union large_integer allocation_size;
        } overlay;
        void ( *cancel_routine )( struct device_object* arg1, struct irp* arg2 );
        void* user_buffer;
        union {
            struct {
                union {
                    struct kdevice_queue_entry device_queue_entry;
                    void* driver_context[ 4 ];
                };
                struct ethread* thread;
                std::int8_t* auxiliary_buffer;
                struct list_entry list_entry;
                union {
                    struct io_stack_location* current_stack_location;
                    std::uint32_t packet_type;
                };
                struct file_object* original_file_object;
                void* irp_extension;
            } overlay;
            struct kapc apc;
            void* completion_key;
        } tail;
    };

    struct kgdtentry {
        std::uint16_t limit_low;
        std::uint16_t base_low;
        union {
            struct {
                std::uint8_t base_mid;
                std::uint8_t flags1;
                std::uint8_t flags2;
                std::uint8_t base_hi;
            } bytes;
            struct {
                std::uint32_t base_mid : 8;
                std::uint32_t type : 5;
                std::uint32_t dpl : 2;
                std::uint32_t pres : 1;
                std::uint32_t limit_hi : 4;
                std::uint32_t sys : 1;
                std::uint32_t reserved_0 : 1;
                std::uint32_t default_big : 1;
                std::uint32_t granularity : 1;
                std::uint32_t base_hi : 8;
            } bits;
        } high_word;
    };

    struct kidtentry {
        std::uint16_t offset;
        std::uint16_t selector;
        std::uint16_t access;
        std::uint16_t extended_offset;
    };

    struct kaffinity_ex {
        std::uint16_t count;
        std::uint16_t size;
        std::uint32_t reserved;
        std::uint32_t bitmap[ 1 ];
    };

    union kexecute_options {
        struct {
            std::uint8_t execute_disable : 1;
            std::uint8_t execute_enable : 1;
            std::uint8_t disable_thunk_emulation : 1;
            std::uint8_t permanent : 1;
            std::uint8_t execute_dispatch_enable : 1;
            std::uint8_t image_dispatch_enable : 1;
            std::uint8_t disable_exception_chain_validation : 1;
            std::uint8_t spare : 1;
        };
        volatile std::uint8_t execute_options;
        std::uint8_t execute_options_nv;
    };

    union kstack_count {
        std::int32_t value;
        struct {
            std::uint32_t state : 3;
            std::uint32_t stack_count : 29;
        };
    };

    struct kprocess {
        dispatcher_header header;
        list_entry profile_list_head;
        std::uint32_t directory_table_base;
        kgdtentry ldt_descriptor;
        kidtentry int21_descriptor;
        list_entry thread_list_head;
        std::uint32_t process_lock;
        std::uint64_t deep_freeze_start_time;
        kaffinity_ex affinity;
        list_entry ready_list_head;
        single_list_entry swap_list_entry;
        volatile kaffinity_ex active_processors;
        union {
            struct {
                std::uint32_t auto_alignment : 1;
                std::uint32_t disable_boost : 1;
                std::uint32_t disable_quantum : 1;
                std::uint32_t deep_freeze : 1;
                std::uint32_t timer_virtualization : 1;
                std::uint32_t check_stack_extents : 1;
                std::uint32_t cache_isolation_enabled : 1;
                std::uint32_t ppm_policy : 3;
                std::uint32_t va_space_deleted : 1;
                std::uint32_t reserved_flags : 21;
            };
            volatile std::int32_t process_flags;
        };
        std::int8_t base_priority;
        std::int8_t quantum_reset;
        std::int8_t visited;
        kexecute_options flags;
        std::uint16_t thread_seed[ 1 ];
        std::uint16_t ideal_processor[ 1 ];
        std::uint16_t ideal_node[ 1 ];
        std::uint16_t ideal_global_node;
        std::uint16_t spare1;
        std::uint16_t iopm_offset;
        void* scheduling_group;
        volatile union kstack_count stack_count;
        list_entry process_list_entry;
        std::uint64_t cycle_time;
        std::uint64_t context_switches;
        std::uint32_t freeze_count;
        std::uint32_t kernel_time;
        std::uint32_t user_time;
        std::uint32_t ready_time;
        void* vdm_trapc_handler;
        std::uint32_t process_timer_delay;
        std::uint64_t kernel_wait_time;
        std::uint64_t user_wait_time;
        std::uint32_t end_padding[ 8 ];
    };

    struct ex_push_lock {
        union {
            struct {
                std::uint32_t locked : 1;
                std::uint32_t waiting : 1;
                std::uint32_t waking : 1;
                std::uint32_t multiple_shared : 1;
                std::uint32_t shared : 28;
            };
            std::uint32_t value;
            void* ptr;
        };
    };

    struct ex_rundown_ref {
        union {
            std::uint32_t count;
            void* ptr;
        };
    };

    struct ex_fast_ref {
        union {
            void* object;
            std::uint32_t ref_cnt : 3;
            std::uint32_t value;
        };
    };

    struct rtl_avl_tree {
        struct rtl_balanced_node* root;
    };

    struct eprocess {
        struct kprocess pcb;
        struct ex_push_lock process_lock;
        void* unique_process_id;
        struct list_entry active_process_links;
        struct ex_rundown_ref rundown_protect;
        void* vdm_objects;
        union {
            std::uint32_t flags2;
            struct {
                std::uint32_t job_not_really_active : 1;
                std::uint32_t accounting_folded : 1;
                std::uint32_t new_process_reported : 1;
                std::uint32_t exit_process_reported : 1;
                std::uint32_t report_commit_changes : 1;
                std::uint32_t last_report_memory : 1;
                std::uint32_t force_wake_charge : 1;
                std::uint32_t cross_session_create : 1;
                std::uint32_t needs_handle_rundown : 1;
                std::uint32_t ref_trace_enabled : 1;
                std::uint32_t pico_created : 1;
                std::uint32_t empty_job_evaluated : 1;
                std::uint32_t default_page_priority : 3;
                std::uint32_t primary_token_frozen : 1;
                std::uint32_t process_verifier_target : 1;
                std::uint32_t restrict_set_thread_context : 1;
                std::uint32_t affinity_permanent : 1;
                std::uint32_t affinity_update_enable : 1;
                std::uint32_t propagate_node : 1;
                std::uint32_t explicit_affinity : 1;
                std::uint32_t process_execution_state : 2;
                std::uint32_t enable_read_vm_logging : 1;
                std::uint32_t enable_write_vm_logging : 1;
                std::uint32_t fatal_access_termination_requested : 1;
                std::uint32_t disable_system_allowed_cpu_set : 1;
                std::uint32_t process_state_change_request : 2;
                std::uint32_t process_state_change_in_progress : 1;
                std::uint32_t in_private : 1;
            };
        };
        union {
            std::uint32_t flags;
            struct {
                std::uint32_t create_reported : 1;
                std::uint32_t no_debug_inherit : 1;
                std::uint32_t process_exiting : 1;
                std::uint32_t process_delete : 1;
                std::uint32_t manage_executable_memory_writes : 1;
                std::uint32_t vm_deleted : 1;
                std::uint32_t outswap_enabled : 1;
                std::uint32_t outswapped : 1;
                std::uint32_t fail_fast_on_commit_fail : 1;
                std::uint32_t wow64_va_space_4gb : 1;
                std::uint32_t address_space_initialized : 2;
                std::uint32_t set_timer_resolution : 1;
                std::uint32_t break_on_termination : 1;
                std::uint32_t deprioritize_views : 1;
                std::uint32_t write_watch : 1;
                std::uint32_t process_in_session : 1;
                std::uint32_t override_address_space : 1;
                std::uint32_t has_address_space : 1;
                std::uint32_t launch_prefetched : 1;
                std::uint32_t background : 1;
                std::uint32_t vm_top_down : 1;
                std::uint32_t image_notify_done : 1;
                std::uint32_t pde_update_needed : 1;
                std::uint32_t vdm_allowed : 1;
                std::uint32_t process_rundown : 1;
                std::uint32_t process_inserted : 1;
                std::uint32_t default_io_priority : 3;
                std::uint32_t process_self_delete : 1;
                std::uint32_t set_timer_resolution_link : 1;
            };
        };
        union large_integer create_time;
        std::uint32_t process_quota_usage[ 2 ];
        std::uint32_t process_quota_peak[ 2 ];
        std::uint32_t peak_virtual_size;
        std::uint32_t virtual_size;
        struct list_entry session_process_links;
        union {
            void* exception_port_data;
            std::uint32_t exception_port_value;
            std::uint32_t exception_port_state : 3;
        };
        struct ex_fast_ref token;
        std::uint32_t mm_reserved;
        struct ex_push_lock address_creation_lock;
        struct ex_push_lock page_table_commitment_lock;
        void* rotate_in_progress;
        void* fork_in_progress;
        void* volatile commit_charge_job;
        struct rtl_avl_tree clone_root;
        volatile std::uint32_t number_of_private_pages;
        volatile std::uint32_t number_of_locked_pages;
        void* win32_process;
        void* volatile job;
        void* section_object;
        void* section_base_address;
        std::uint32_t cookie;
        void* working_set_watch;
        void* win32_window_station;
        void* inherited_from_unique_process_id;
        void* ldt_information;
        volatile std::uint32_t owner_process_id;
        void* peb;
        void* session;
        void* spare1;
        void* quota_block;
        void* object_table;
        void* debug_port;
        void* pae_top;
        void* device_map;
        void* etw_data_source;
        std::uint64_t page_directory_pte;
        void* image_file_pointer;
        std::uint8_t image_file_name[ 15 ];
    };

    struct rtl_balanced_node {
        union {
            rtl_balanced_node* children[ 2 ];
            struct {
                rtl_balanced_node* left;
                rtl_balanced_node* right;
            };
        };
        union {
            std::uint8_t red : 1;
            rtl_balanced_node* parent;
            std::uint64_t value;
        };
    };

    typedef large_integer physical_address;

    struct physical_memory_range {
        physical_address base_address;
        large_integer number_of_bytes;
    };

    union cr3 {
        std::uint64_t flags;

        struct {
            std::uint64_t pcid : 12;
            std::uint64_t pfn : 36;
            std::uint64_t reserved_1 : 12;
            std::uint64_t reserved_2 : 3;
            std::uint64_t pcid_invalidate : 1;
        };
    };

    union virtual_address {
        void* value;
        struct {
            std::uint64_t offset : 12;
            std::uint64_t pte_index : 9;
            std::uint64_t pde_index : 9;
            std::uint64_t pdpte_index : 9;
            std::uint64_t pml4e_index : 9;
            std::uint64_t reserved : 16;
        };
    };

    struct mm_copy_address {
        union {
            std::uint64_t virtual_address;
            physical_address physical_address;
        };
    };

    struct mouse_input_data {
        std::uint16_t unit_id;
        std::uint16_t flags;
        union {
            std::uint32_t buttons;
            struct {
                std::uint16_t button_flags;
                std::uint16_t button_data;
            };
        };
        std::uint32_t raw_buttons;
        std::int32_t last_x;
        std::int32_t last_y;
        std::uint32_t extra_information;
    };

    typedef void( *mouse_class_service_callback )(
        device_object* DeviceObject,
        mouse_input_data* InputDataStart,
        mouse_input_data* InputDataEnd,
        std::uint32_t* InputDataConsumed
        );

    struct mouse_object {
        device_object* mouse_device;
        mouse_class_service_callback service_callback;
    };

    struct ldr_data_table_entry {
        list_entry in_load_order_links;
        list_entry in_memory_order_links;
        list_entry in_initialization_order_links;
        void* dll_base;
        void* entry_point;
        std::uint32_t size_of_image;
        unicode_string full_dll_name;
        unicode_string base_dll_name;
        union {
            std::uint8_t flag_group[ 4 ];
            std::uint32_t flags;
            struct {
                std::uint32_t packaged_binary : 1;
                std::uint32_t marked_for_removal : 1;
                std::uint32_t image_dll : 1;
                std::uint32_t load_notifications_sent : 1;
                std::uint32_t telemetry_entry_processed : 1;
                std::uint32_t process_static_import : 1;
                std::uint32_t in_legacy_lists : 1;
                std::uint32_t in_indexes : 1;
                std::uint32_t shim_dll : 1;
                std::uint32_t in_exception_table : 1;
                std::uint32_t reserved_flags1 : 2;
                std::uint32_t load_in_progress : 1;
                std::uint32_t load_config_processed : 1;
                std::uint32_t entry_processed : 1;
                std::uint32_t protect_delay_load : 1;
                std::uint32_t reserved_flags3 : 2;
                std::uint32_t dont_call_for_threads : 1;
                std::uint32_t process_attach_called : 1;
                std::uint32_t process_attach_failed : 1;
                std::uint32_t cor_deferred_validate : 1;
                std::uint32_t cor_image : 1;
                std::uint32_t dont_relocate : 1;
                std::uint32_t cor_il_only : 1;
                std::uint32_t chpe_image : 1;
                std::uint32_t reserved_flags5 : 2;
                std::uint32_t redirected : 1;
                std::uint32_t reserved_flags6 : 2;
                std::uint32_t compat_database_processed : 1;
            };
        };
        std::uint16_t obsolete_load_count;
        std::uint16_t tls_index;
        list_entry hash_links;
        std::uint32_t time_date_stamp;
        void* entry_point_activation_context;
        void* lock;
        void* ddag_node;
        list_entry node_module_link;
        void* load_context;
        void* parent_dll_base;
        void* switch_back_context;
        rtl_balanced_node base_address_index_node;
        rtl_balanced_node mapping_info_index_node;
        std::uint64_t original_base;
        large_integer load_time;
        std::uint32_t base_name_hash_value;
        enums::ldr_dll_load_reason load_reason;
        std::uint32_t implicit_path_options;
        std::uint32_t reference_count;
        std::uint32_t dependent_load_flags;
        std::uint8_t signing_level;
    };

    struct image_file_header {
        std::uint16_t machine;
        std::uint16_t number_of_sections;
        std::uint32_t time_date_stamp;
        std::uint32_t pointer_to_symbol_table;
        std::uint32_t number_of_symbols;
        std::uint16_t size_of_optional_header;
        std::uint16_t characteristics;
    };

    struct image_optional_header64 {
        std::uint16_t magic;
        std::uint8_t major_linker_version;
        std::uint8_t minor_linker_version;
        std::uint32_t size_of_code;
        std::uint32_t size_of_initialized_data;
        std::uint32_t size_of_uninitialized_data;
        std::uint32_t address_of_entry_point;
        std::uint32_t base_of_code;
        std::uint64_t image_base;
        std::uint32_t section_alignment;
        std::uint32_t file_alignment;
        std::uint16_t major_operating_system_version;
        std::uint16_t minor_operating_system_version;
        std::uint16_t major_image_version;
        std::uint16_t minor_image_version;
        std::uint16_t major_subsystem_version;
        std::uint16_t minor_subsystem_version;
        std::uint32_t win32_version_value;
        std::uint32_t size_of_image;
        std::uint32_t size_of_headers;
        std::uint32_t checksum;
        std::uint16_t subsystem;
        std::uint16_t dll_characteristics;
        std::uint64_t size_of_stack_reserve;
        std::uint64_t size_of_stack_commit;
        std::uint64_t size_of_heap_reserve;
        std::uint64_t size_of_heap_commit;
        std::uint32_t loader_flags;
        std::uint32_t number_of_rva_and_sizes;
        image_data_directory data_directory[ 16 ];
    };

    struct image_nt_headers64 {
        std::uint32_t signature;
        image_file_header file_header;
        image_optional_header64 optional_header;
    };

    struct image_section_header {
        std::uint8_t name[ 8 ];
        union {
            std::uint32_t physical_address;
            std::uint32_t virtual_size;
        } misc;
        std::uint32_t virtual_address;
        std::uint32_t size_of_raw_data;
        std::uint32_t pointer_to_raw_data;
        std::uint32_t pointer_to_relocations;
        std::uint32_t pointer_to_linenumbers;
        std::uint16_t number_of_relocations;
        std::uint16_t number_of_linenumbers;
        std::uint32_t characteristics;
    };
}