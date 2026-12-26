#include <stdint.h>
#include <kernel/log.h>
#include <kernel/gdt.h>
#include "load_gdt.h"

#define GDT_COUNT 5

struct __attribute__ ((packed)) {
	uint16_t limit_low;
	uint32_t base_low  : 24;
	uint8_t accessed   : 1;
	uint8_t read_write : 1;
	uint8_t direction_conforming : 1;
	uint8_t executable : 1;
	uint8_t descriptor_type : 1;
	uint8_t privilege_level : 2;
	uint8_t present : 1;
	uint8_t limit_high : 4;
	uint8_t reserved : 1;
	uint8_t long_mode : 1;
	uint8_t size_flag : 1;
	uint8_t granularity : 1;
	uint8_t base_high;
} GDT[GDT_COUNT];

void init_gdt() {
	// GDT[0] is zero initialized

	// Kernel Mode Code Segment
	GDT[1].limit_low = 0xFFFF;
	GDT[1].limit_high = 0xF;
	GDT[1].base_low = 0;
	GDT[1].base_high = 0;
	GDT[1].accessed = 1;
	GDT[1].read_write = 1;
	GDT[1].direction_conforming = 0;
	GDT[1].executable = 1;
	GDT[1].descriptor_type = 1;
	GDT[1].privilege_level = 0;
	GDT[1].present = 1;
	GDT[1].reserved = 0;
	GDT[1].long_mode = 0;
	GDT[1].size_flag = 1;
	GDT[1].granularity = 1;

	// Kernel Mode Data Segment
	GDT[2].limit_low = 0xFFFF;
	GDT[2].limit_high = 0xF;
	GDT[2].base_low = 0;
	GDT[2].base_high = 0;
	GDT[2].accessed = 1;
	GDT[2].read_write = 1;
	GDT[2].direction_conforming = 0;
	GDT[2].executable = 0;
	GDT[2].descriptor_type = 1;
	GDT[2].privilege_level = 0;
	GDT[2].present = 1;
	GDT[2].reserved = 0;
	GDT[2].long_mode = 0;
	GDT[2].size_flag = 1;
	GDT[2].granularity = 1;

	// User Mode Code Segment
	GDT[3].limit_low = 0xFFFF;
	GDT[3].limit_high = 0xF;
	GDT[3].base_low = 0;
	GDT[3].base_high = 0;
	GDT[3].accessed = 1;
	GDT[3].read_write = 1;
	GDT[3].direction_conforming = 0;
	GDT[3].executable = 1;
	GDT[3].descriptor_type = 1;
	GDT[3].privilege_level = 3;
	GDT[3].present = 1;
	GDT[3].reserved = 0;
	GDT[3].long_mode = 0;
	GDT[3].size_flag = 1;
	GDT[3].granularity = 1;

	// User Mode Data Segment
	GDT[4].limit_low = 0xFFFF;
	GDT[4].limit_high = 0xF;
	GDT[4].base_low = 0;
	GDT[4].base_high = 0;
	GDT[4].accessed = 1;
	GDT[4].read_write = 1;
	GDT[4].direction_conforming = 0;
	GDT[4].executable = 0;
	GDT[4].descriptor_type = 1;
	GDT[4].privilege_level = 3;
	GDT[4].present = 1;
	GDT[4].reserved = 0;
	GDT[4].long_mode = 0;
	GDT[4].size_flag = 1;
	GDT[4].granularity = 1;

	// TODO: Task State Segment?

	load_gdt(sizeof(GDT), (uint32_t)&GDT);
	log_msgf(LOG_INFO, "GDT", "Loaded GDT from %p", &GDT);
}
