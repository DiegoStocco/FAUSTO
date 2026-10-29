#ifndef UNIT_TEST_H
#define UNIT_TEST_H

#include <kernel/log.h>

#define K_ASSERT(cond, unit) do { \
	if (!(cond)) { \
		broadcast_status(BROADCAST_FAIL, unit); \
        	asm volatile("cli; hlt"); \ 
    	} else { \
		broadcast_status(BROADCAST_OK, unit); \
	} \	
} while(0)

#endif
