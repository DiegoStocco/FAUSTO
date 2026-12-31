#ifndef MEMORY_H
#define MEMORY_H

#include <stdint.h>
#include <stddef.h>

void init_memory(void *multiboot_info);

void* kmalloc(size_t size, int flags);
void kfree(void* ptr);

#endif
