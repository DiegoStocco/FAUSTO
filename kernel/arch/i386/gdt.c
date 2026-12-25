#include <stdint.h>

typedef struct __attribute__ ((packed)) {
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
} gdt_entry;
