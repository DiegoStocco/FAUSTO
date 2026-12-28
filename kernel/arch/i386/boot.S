/* Declare constanst for the multiboot header */
.set ALIGN, 	1<<0			/* align loaded modules on page boundaries */
.set MEMINFO, 	1<<1			/* provide memory map */
.set FLAGS,	ALIGN | MEMINFO		/* Multiboot 'flag' field */
.set MAGIC,	0x1BADB002		/* Magic number for bootloader */
.set CHECKSUM,	-(MAGIC + FLAGS)	/* checksum of above, to prove it's for multiboot */

.section .multiboot, "aw"
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

/* Small 16 KiB stack inizialization */

.section .bss, "aw", @nobits

.align 16
stack_bottom:
.skip 16384 # 16 KiB
stack_top:

.align 4096
page_directory:
	.skip 4096

.align 4096
page_table:
	.skip 4096

/* This is put on top of the binary, if it is executed directly where it is loaded */
.section .realtext.entry, "a"
	jmp _start

.section .realtext, "a"
.global _start
.type _start, @function
_start:

	/* 32-bit protected mode, no interrupts or paging active */
	cli
	/* setting up stack pointer */
	mov $(stack_top - 0xC0000000), %esp

	# Save multiboot parameters in the C stack
	push %ebx	# Second arg (multiboot_info)
	push %eax	# Frist arg (0x2BADB02)

	# populating first page table (from _kernel_start to _kernel_end)
	movl $_kernel_start, %edi
	shr $10, %edi
	addl $(page_table - 0xC0000000), %edi	# Pointer to page table
	xorl %eax, %eax	

	movl $_kernel_start, %esi

	# Setup page table
	# This assumes the kernel is less than 3MiB
1:
	cmpl $(_kernel_end - 0xC0000000), %esi
	jge 2f

	mov %esi, %edx	# Set address in page table
	orl $0x03, %edx	# Flags: present and read/write
	mov %edx, (%edi)

	addl $4096, %esi
	addl $4, %edi
	jmp 1b
2:
	# Map video memory to 0xC03FF000 (present and read/write)
	movl $(0x000B8000 | 0x03), page_table - 0xC0000000 + 1023*4

	# Map the page table to both virtual addresses 0x00000000 and 0xC0000000.
	movl $(page_table - 0xC0000000 + 0x003), page_directory - 0xC0000000 + 0
	movl $(page_table - 0xC0000000 + 0x003), page_directory - 0xC0000000 + 768 * 4

	# load the cr3 register with the address of the page directory
	movl $(page_directory - 0xC0000000), %eax
	movl %eax, %cr3

	# Enabling paging in the 31st bit in cr0 register
	movl %cr0, %eax
	orl $0x80000000, %eax
	movl %eax, %cr0

	lea higher_half, %ecx
	jmp *%ecx

.section .text
higher_half:
	# Unmap the identity mapping
	movl $0x0, page_directory + 0

	# Reload cr3
	movl %cr3, %eax
	movl %eax, %cr3

	# Set up the stack with the higher half address
	mov $stack_top, %esp
	
	# Enter the kernel
	call kernel_main

	# Infinite loop
	cli
loop:	hlt
	jmp loop

# .size _start, . - _start
