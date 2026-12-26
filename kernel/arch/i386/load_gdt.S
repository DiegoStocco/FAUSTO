.section .data
gdtr:
	.short 0    // For size storage
	.long 0     // For base storage


.section .text
// load_gdt(uint16_t size, uint32_t base)
.global load_gdt
.type load_gdt @function
load_gdt:
	mov   4(%esp), %ax
	dec   %ax           // gdtr must contain the size of the table minus one
	mov   %ax, gdtr
	mov   8(%esp), %eax
	mov   %eax, gdtr+2
	lgdt  gdtr
	call reload_segments
	ret

reload_segments:
	ljmp $0x08, $reload_cs
	reload_cs:
	mov $0x10, %ax
	mov %ax, %ds
	mov %ax, %ds
	mov %ax, %es
	mov %ax, %fs
	mov %ax, %gs
	mov %ax, %ss
	ret
