#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "vga.h"

// VGA base options //
#define VGA_WIDTH	80
#define VGA_HEIGHT	25
#define VGA_MEMORY	0xC03FF000

// VGA memory pointer
uint16_t* vga_buffer = (uint16_t*)VGA_MEMORY;

// Terminal buffer
// uint16_t cause VGA char is 2 bytes
uint16_t terminal_buffer[VGA_WIDTH*VGA_HEIGHT];
uint16_t* terminal_buffer_ptr = (uint16_t*)terminal_buffer;

size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;

void write_to_buffer(size_t offset, uint16_t val) {
	terminal_buffer_ptr[offset] = val;
	vga_buffer[offset] = val;
}

// Initializes base terminal properties such as color
void terminal_initialize(void) {
	terminal_row = 0;
	terminal_column = 0;
	terminal_color = vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);

	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			write_to_buffer(index, vga_entry(' ', terminal_color));
		}
	}
}

void terminal_setcolor(uint8_t fg, uint8_t bg) {
	terminal_color = vga_entry_color(fg, bg);
}

void sync_vga_buffer() {
	memcpy(vga_buffer, terminal_buffer_ptr, VGA_WIDTH*VGA_HEIGHT*sizeof(uint16_t)); 
}


void scroll_buffer() {
	// Moves every line by one line up starting from the second
	for (size_t i = 1; i < VGA_HEIGHT; i++) {
		memcpy(terminal_buffer_ptr + (i-1) * VGA_WIDTH,
			terminal_buffer_ptr + i * VGA_WIDTH,
			VGA_WIDTH * sizeof(uint16_t)
		);
	}

	for (size_t i = 0; i < VGA_WIDTH; i++) {
		size_t index = (VGA_HEIGHT - 1) * VGA_WIDTH + i;
		write_to_buffer(index, vga_entry(' ', terminal_color));
	}

	sync_vga_buffer();
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
	const size_t index = y * VGA_WIDTH + x;
	write_to_buffer(index, vga_entry(c, color));
}

void terminal_putchar(char c) {
	switch (c) {
		case '\n':
			// Overflow for scroll
			terminal_row++;
			if (terminal_row >= VGA_HEIGHT) { // LF
				scroll_buffer();
				terminal_row = VGA_HEIGHT - 1;
			}
			terminal_column = 0; // CR
			break;
		case '\r':
			terminal_column = 0;
			break;
		case '\b':
			write_to_buffer((VGA_WIDTH*terminal_row-1)+terminal_column--, 0);
			break;
		case '\t':
			terminal_column += 4;
			break;
		default:
			terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
			if (terminal_column++ == VGA_WIDTH) {
				terminal_column = 0;
				terminal_row++;
				if (terminal_row == VGA_HEIGHT){
					scroll_buffer();
				}
			}
	}
}

void terminal_write(const char* data, size_t size) {
	for (size_t i = 0; i < size; i++)
		terminal_putchar(data[i]);
}

void terminal_writestring(const char* data) {
	terminal_write(data, strlen(data));
}

