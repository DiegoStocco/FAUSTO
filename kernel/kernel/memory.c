#include <kernel/memory.h>
#include <stdint.h>
#include <kernel/unit_test.h>

void* kmalloc(size_t size, int flags) {
	(void)flags;
	if (size == 0) return NULL;
	K_ASSERT(0, "kmalloc not implemented");
}

void kfree(void* ptr) {
	if (!ptr) return;
	K_ASSERT(0, "kfree not implemented");
}
