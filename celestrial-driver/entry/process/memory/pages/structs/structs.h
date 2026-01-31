#pragma once
#include <entry/std/std.h>

namespace process::memory::pages::structs {
	union cr3_t {
		std::uint64_t flags;
		struct {
			std::uint64_t reserved1 : 3;
			std::uint64_t page_level_write_through : 1;
			std::uint64_t page_level_cache_disable : 1;
			std::uint64_t reserved2 : 7;
			std::uint64_t dirbase : 36;
			std::uint64_t reserved3 : 16;
		};
	};

	union pml4e_t {
		std::uint64_t value;
		struct {
			std::uint64_t present : 1;           // Must be 1, region invalid if 0.
			std::uint64_t rw : 1;                 // If 0, writes not allowed.
			std::uint64_t user_supervisor : 1;   // If 0, user-mode accesses not allowed.
			std::uint64_t page_write_through : 1; // Determines the memory type used to access PDPT.
			std::uint64_t page_cache : 1;        // Determines the memory type used to access PDPT.
			std::uint64_t accessed : 1;          // If 0, this entry has not been used for translation.
			std::uint64_t Ignored1 : 1;
			std::uint64_t page_size : 1;         // Must be 0 for PML4E.
			std::uint64_t Ignored2 : 4;
			std::uint64_t pfn : 36;              // The page frame number of the PDPT of this PML4E.
			std::uint64_t reserved : 4;
			std::uint64_t Ignored3 : 11;
			std::uint64_t nx : 1;                // If 1, instruction fetches not allowed.
		};
	};

	union pdpte_t {
		std::uint64_t value;
		struct {
			std::uint64_t present : 1;            // Must be 1, region invalid if 0.
			std::uint64_t rw : 1;                 // If 0, writes not allowed.
			std::uint64_t user_supervisor : 1;    // If 0, user-mode accesses not allowed.
			std::uint64_t page_write : 1;          // Determines the memory type used to access PD.
			std::uint64_t page_cache : 1;         // Determines the memory type used to access PD.
			std::uint64_t accessed : 1;           // If 0, this entry has not been used for translation.
			std::uint64_t Ignored1 : 1;
			std::uint64_t page_size : 1;          // If 1, this entry maps a 1GB page.
			std::uint64_t Ignored2 : 4;
			std::uint64_t pfn : 36;               // The page frame number of the PD of this PDPTE.
			std::uint64_t reserved : 4;
			std::uint64_t Ignored3 : 11;
			std::uint64_t nx : 1;                 // If 1, instruction fetches not allowed.
		};
	};


	union pde_t {
		std::uint64_t value;
		struct {
			std::uint64_t present : 1;            // Must be 1, region invalid if 0.
			std::uint64_t rw : 1;                 // If 0, writes not allowed.
			std::uint64_t user_supervisor : 1;    // If 0, user-mode accesses not allowed.
			std::uint64_t page_write : 1;          // Determines the memory type used to access PD.
			std::uint64_t page_cache : 1;         // Determines the memory type used to access PD.
			std::uint64_t accessed : 1;           // If 0, this entry has not been used for translation.
			std::uint64_t Ignored1 : 1;
			std::uint64_t page_size : 1;          // If 1, this entry maps a 1GB page.
			std::uint64_t Ignored2 : 4;
			std::uint64_t pfn : 36;               // The page frame number of the PD of this PDPTE.
			std::uint64_t reserved : 4;
			std::uint64_t Ignored3 : 11;
			std::uint64_t nx : 1;                 // If 1, instruction fetches not allowed.
		};


		struct {
			std::uint64_t present : 1;
			std::uint64_t readWrite : 1;
			std::uint64_t userSupervisor : 1;
			std::uint64_t pageWriteThrough : 1;
			std::uint64_t pageCacheDisable : 1;
			std::uint64_t accessed : 1;
			std::uint64_t dirty : 1;
			std::uint64_t largePage : 1;
			std::uint64_t global : 1;
			std::uint64_t ignored0 : 3;
			std::uint64_t PageAttributeTable : 1;
			std::uint64_t reserved0 : 8;
			std::uint64_t pageFrameNumber : 29;
			std::uint64_t Reserved1 : 2;
			std::uint64_t ignored1 : 7;
			std::uint64_t protectionKey : 4;
			std::uint64_t noExecute : 1;
		}large;
	};

	union pte_t {
		std::uint64_t value;
		struct {
			std::uint64_t present : 1;          // Must be 1, region invalid if 0.
			std::uint64_t rw : 1;               // If 0, writes not allowed.
			std::uint64_t user_supervisor : 1;  // If 0, user-mode accesses not allowed.
			std::uint64_t page_write : 1;        // Determines the memory type used to access the memory.
			std::uint64_t page_cache : 1;       // Determines the memory type used to access the memory.
			std::uint64_t accessed : 1;         // If 0, this entry has not been used for translation.
			std::uint64_t dirty : 1;             // If 0, the memory backing this page has not been written to.
			std::uint64_t page_access_type : 1;  // Determines the memory type used to access the memory.
			std::uint64_t global : 1;            // If 1 and the PGE bit of CR4 is set, translations are global.
			std::uint64_t ignored2 : 3;
			std::uint64_t pfn : 36;             // The page frame number of the backing physical page.
			std::uint64_t reserved : 4;
			std::uint64_t ignored3 : 7;
			std::uint64_t protect_key : 4;       // If the PKE bit of CR4 is set, determines the protection key.
			std::uint64_t nx : 1;               // If 1, instruction fetches not allowed.
		};
	};

	union virt_addr_t {
		std::uint64_t value;
		struct {
			std::uint64_t offset : 12;
			std::uint64_t pt_index : 9;
			std::uint64_t pd_index : 9;
			std::uint64_t pdpt_index : 9;
			std::uint64_t pml4_index : 9;
			std::uint64_t reserved : 16;
		};
	};
}