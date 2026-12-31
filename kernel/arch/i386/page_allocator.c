#include <kernel/unit_test.h>
#include <kernel/memory.h>


void init_memory(void *multiboot_info) {
	(void)multiboot_info;
	K_ASSERT(0, "init_memory not implemented");
}

