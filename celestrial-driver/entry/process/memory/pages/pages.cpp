#include <entry/process/memory/pages/pages.h>

std::uint64_t process::memory::pages::translate_address( std::uint64_t directory_table_base, std::uint64_t virtual_address ) {
    const structs::cr3_t dtb{ .flags = directory_table_base };
    const structs::virt_addr_t va{ .value = virtual_address };

    structs::pml4e_t pml4{};
    const auto pml4_address = reinterpret_cast< structs::pml4e_t* >( dtb.dirbase << 12 ) + va.pml4_index;
    if (memory::read_physical_address( ( std::uint64_t ) pml4_address, &pml4, sizeof( structs::pml4e_t )))
        return 0;

    structs::pdpte_t pdpt{};
    const auto pdpt_address = reinterpret_cast< structs::pdpte_t* >( pml4.pfn << 12 ) + va.pdpt_index;
    if ( memory::read_physical_address( ( std::uint64_t ) pdpt_address, &pdpt, sizeof( structs::pdpte_t ) ) )
        return 0;

    if ( pdpt.page_size )
        return ( pdpt.pfn << 30 ) + ( va.pd_index << 12 ) + ( va.pt_index << 12 ) + va.offset;

    structs::pde_t pd{};
    const auto pd_address = reinterpret_cast< structs::pde_t* >( pdpt.pfn << 12 ) + va.pd_index;
    if ( memory::read_physical_address( ( std::uint64_t ) pd_address, &pd, sizeof( structs::pde_t )))
        return 0;

    if ( pdpt.page_size )
        return ( pdpt.pfn << 21 ) + ( va.pt_index << 12 ) + va.offset;

    structs::pte_t pt{};
    const auto pt_address = reinterpret_cast< structs::pte_t* >( pd.pfn << 12 ) + va.pt_index;
    if ( memory::read_physical_address( ( std::uint64_t ) pt_address, &pt, sizeof( structs::pte_t )))
        return 0;

    return ( pt.pfn << 12 ) + va.offset;
}

std::uint64_t process::memory::pages::translate_page( std::uint64_t directory_table_base, std::uint64_t virtual_address, std::uint64_t& next_page ) {
    const structs::cr3_t dtb{ .flags = directory_table_base };
    const structs::virt_addr_t va{ .value = virtual_address };

    structs::pml4e_t pml4{};
    const auto pml4_address = reinterpret_cast< structs::pml4e_t* >( dtb.dirbase << 12 ) + va.pml4_index;
    if ( memory::read_physical_address( ( std::uint64_t ) pml4_address, &pml4, sizeof( structs::pml4e_t ) ) )
        return 0;

    structs::pdpte_t pdpt{};
    const auto pdpt_address = reinterpret_cast< structs::pdpte_t* >( pml4.pfn << 12 ) + va.pdpt_index;
    if ( memory::read_physical_address( ( std::uint64_t ) pdpt_address, &pdpt, sizeof( structs::pdpte_t ) ) )
        return 0;

    if ( pdpt.page_size ) {
        next_page = ( virtual_address & ~( page_size_1gb - 1 ) ) + page_size_1gb;
        return ( pdpt.pfn << 30 ) + ( va.pd_index << 21 ) + ( va.pt_index << 12 ) + va.offset;
    }

    structs::pde_t pd{};
    const auto pd_address = reinterpret_cast< structs::pde_t* >( pdpt.pfn << 12 ) + va.pd_index;
    if ( memory::read_physical_address( ( std::uint64_t ) pd_address, &pd, sizeof( structs::pde_t ) ) )
        return 0;

    if ( pdpt.page_size ) {
        next_page = ( virtual_address & ~( page_size_1gb - 1 ) ) + page_size_1gb;
        return ( pdpt.pfn << 30 ) + ( va.pd_index << 21 ) + ( va.pt_index << 12 ) + va.offset;
    }

    structs::pte_t pt{};
    const auto pt_address = reinterpret_cast< structs::pte_t* >( pd.pfn << 12 ) + va.pt_index;
    if ( memory::read_physical_address( ( std::uint64_t ) pt_address, &pt, sizeof( structs::pte_t ) ) )
        return 0;

    next_page = ( virtual_address & ( page_size_4kb - 1 ) ) + page_size_4kb;
    return ( pt.pfn << 12 ) + va.offset;
}

std::uint64_t process::memory::pages::scan_pages( ) {
    auto physical_memory_ranges = std::exports::mm_get_physical_memory_ranges( );
    if ( !physical_memory_ranges )
        return 0;

    for ( std::uint64_t i = 0; i < 512; i++ ) {
        auto& range = physical_memory_ranges[ i ];

        auto start_pfn = range.base_address.quad_part;
        auto end_pfn = start_pfn + range.number_of_bytes.quad_part;
        if ( !start_pfn && !end_pfn )
            continue;

        for ( std::uint64_t current_pfn = 0; current_pfn < end_pfn; current_pfn += page_size_4kb ) {
            auto physical_address = translate_address( current_pfn, process::base_address );
            if ( !physical_address )
                continue;

            std::uint16_t e_magic = 0;
            if ( memory::read_physical_address( physical_address, &e_magic, sizeof( std::uint16_t ) ) )
                continue;

            if ( e_magic == e_magic_mz )
                return current_pfn;
        }
    }

    return 0;
}