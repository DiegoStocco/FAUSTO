#include <string.h>
#include <kernel/page_allocator.h>
#include <kernel/log.h>
#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

typedef struct {
	uint32_t next_offset; // size of structure - 4
	uint64_t base_addr;
	uint64_t length;
	uint32_t type;
} memory_map_t;

extern int _kernel_start_phys;
extern int _kernel_end_phys;

#define MMAP_LENGTH_OFFSET 44
#define MMAP_ADDR_OFFSET 48

#define MMAP_TYPE_AVAILABLE 1
// #define MMAP_TYPE_ACPI 3
// #define MMAP_TYPE_PRESERVE 4
// #define MMAP_TYPE_DEFECTIVE 5

#define PAGE_SIZE_EXP 12
#define PAGE_SIZE (1<<PAGE_SIZE_EXP)
#define ALIGN_PREV_PAGE(x) ((x) & ~(PAGE_SIZE-1))
#define ALIGN_NEXT_PAGE(x) (((x) + PAGE_SIZE - 1) & ~(PAGE_SIZE-1))
#define ADDR_TO_PHYS_PAGE(x) ((x) >> PAGE_SIZE_EXP)

#define MAX_PAGES (1024*1024)
// Every bit is a 4KiB page. 0 is unavailable, 1 is available
uint32_t physical_memory_bitmap[ MAX_PAGES / (sizeof(uint32_t) * 8) ];
#define BITS_IN_BITMAP (8 * sizeof(physical_memory_bitmap[0]))
uint32_t free_pages = 0;

static void set_aligned_region(uint64_t start, uint64_t length, bool available) {
	uint32_t start_page = ADDR_TO_PHYS_PAGE(start);
	uint32_t end_page = ADDR_TO_PHYS_PAGE(start + length);

	// TODO: Maybe do this efficiently, doing 32 entry at a time
	for(uint32_t i = start_page; i < end_page; i++) {
		const uint32_t index = i / BITS_IN_BITMAP;
		const uint32_t bit_pos = i % BITS_IN_BITMAP;
		const uint32_t bit = (1u << bit_pos);
		if(available) {
			if(!(physical_memory_bitmap[index] & bit)) free_pages++;
			physical_memory_bitmap[index] |= bit;
		}
		else {
			if(physical_memory_bitmap[index] & bit) free_pages--;
			physical_memory_bitmap[index] &= ~bit;
		}
	}
}

// Free the region [start, start + length)
// if a page is half-contained in the interval it isn't marked as free.
static void free_region(uint64_t start, uint64_t length) {
	start = ALIGN_NEXT_PAGE(start);
	length = ALIGN_PREV_PAGE(length);
	set_aligned_region(start, length, 1);
}

static void allocate_region(uint64_t start, uint64_t length) {
	start = ALIGN_PREV_PAGE(start);
	length = ALIGN_NEXT_PAGE(length);
	set_aligned_region(start, length, 0);
}

void init_memory(void *multiboot_info) {
	// Initialize bitmap as unavailable
	bzero(physical_memory_bitmap, sizeof(physical_memory_bitmap));

	// Get mmap
	// (see https://www.gnu.org/software/grub/manual/multiboot/multiboot.html#Boot-information-format)
	uint32_t memory_map_len = *(uint32_t*)(multiboot_info + MMAP_LENGTH_OFFSET);
	memory_map_t* memory_map = (memory_map_t*)(*(char**)(multiboot_info + MMAP_ADDR_OFFSET) + 0xC0000000);

	for(size_t position = 0; position < memory_map_len; position += memory_map->next_offset + 4) {
		// Mark as free pages from memory map
		if(memory_map->type == MMAP_TYPE_AVAILABLE) {
			free_region(memory_map->base_addr, memory_map->length);
		}
		// The map is zeroed at boot, so we don't have to handle other types (for now)

		memory_map = (memory_map_t*)((char*)memory_map + memory_map->next_offset + 4);
	}

	// Set as occupied the memory used by the kernel
	allocate_region((uintptr_t)&_kernel_start_phys, (uintptr_t)(&_kernel_end_phys - &_kernel_start_phys));

	log_msgf(LOG_INFO, "memory", "%d pages available", free_pages);

	return;
}
