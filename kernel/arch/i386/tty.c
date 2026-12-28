#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "vga.h"

// VGA base options //
#define VGA_WIDTH	80
#define VGA_HEIGHT	25
#define VGA_MEMORY	0xC03FF000

size_t terminal_row;
size_t terminal_column;
uint8_t terminal_color;
uint16_t* terminal_buffer = (uint16_t*)VGA_MEMORY;

void terminal_initialize(void) {
	terminal_row = 0;
	terminal_column = 0;
	terminal_color = vga_entry_color(VGA_COLOR_WHITE, VGA_COLOR_BLACK);

	for (size_t y = 0; y < VGA_HEIGHT; y++) {
		for (size_t x = 0; x < VGA_WIDTH; x++) {
			const size_t index = y * VGA_WIDTH + x;
			terminal_buffer[index] = vga_entry(' ', terminal_color);
		}
	}
}

void terminal_setcolor(uint8_t fg, uint8_t bg) {
	terminal_color = vga_entry_color(fg, bg);
}

void terminal_putentryat(char c, uint8_t color, size_t x, size_t y) {
	const size_t index = y * VGA_WIDTH + x;
	terminal_buffer[index] = vga_entry(c, color);
}

void terminal_putchar(char c) {
	if (c == '\n') {
        terminal_row++;
		if (terminal_row >= VGA_HEIGHT) { // LF
			terminal_row = 0;	
			bzero(terminal_buffer, VGA_WIDTH*VGA_HEIGHT*2);
		}
		terminal_column = 0; // CR
	} else if (c == '\r') {
		terminal_column = 0;
	} else if (c == '\b') {
		
		terminal_buffer[(VGA_WIDTH*terminal_row-1)+terminal_column--] = 0;
	} else if (c == '\t') {
		terminal_column += 4;
	} else { 
		terminal_putentryat(c, terminal_color, terminal_column, terminal_row);
		if (terminal_column++ == VGA_WIDTH) {
			terminal_column = 0;
			if (terminal_row++ == VGA_HEIGHT){
				terminal_row = 0;
				bzero(terminal_buffer, VGA_WIDTH*VGA_HEIGHT*2);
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

