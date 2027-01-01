ENTRY(_start)

SECTIONS
{
	/* 64kb Offset */
	. = 0x10000;

	_kernel_start_phys = .;
	_kernel_start_virt = . + 0xC0000000;

	.realtext.entry : {
		*(.realtext.entry)
	}

	/* Multiboot header */
	.multiboot : {
		*(.multiboot)
	}

	.realtext : {
		*(.realtext)
	}

	/* Higher half section */
	. += 0xC0000000;

	.text : AT (ADDR (.text) - 0xC0000000)
	{
		*(.text)
	}
	
	/* Read-only data */
	.rodata ALIGN(4K) : AT(ADDR (.rodata) - 0xC0000000)
	{
		*(.rodata)
	}

	/* Read-write data (initialized) */
	.data ALIGN(4K) : AT(ADDR (.data) - 0xC0000000)
	{
		*(.data)
	}

	/* Read-write data (uninitialized) and stack */
	.bss ALIGN(4K) : AT(ADDR (.bss) - 0xC0000000)
	{
		*(COMMON)
		*(.bss)
	}

	_kernel_end_phys = . - 0xC0000000;
	_kernel_end_virt = .;
}
