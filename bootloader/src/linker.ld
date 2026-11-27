ENTRY(_start)

SECTIONS
{
	. = 0x7C00;

	.text : 
	{
		*(.boot)
		*(.text)
		*(.rodata)
		*(.data)
	}

	/DISCARD/ :
	{
		*(.comment)
		*(.note*)
		*(.eh_frame*)
	}
}
