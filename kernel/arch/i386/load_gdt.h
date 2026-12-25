#ifndef LOAD_GDT_H
#define LOAD_GDT_H

#include <stdint.h>

extern void load_gdt(uint16_t size, uint32_t base);

#endif
