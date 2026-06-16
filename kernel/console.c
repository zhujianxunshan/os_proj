#include "console.h"
#include "io.h"

static volatile u16 *vga = (volatile u16 *)0xb8000;
static int row;
static int col;
static u8 color = 0x0f;

static void serial_init(void) {
    outb(0x3f8 + 1, 0x00);
    outb(0x3f8 + 3, 0x80);
    outb(0x3f8 + 0, 0x03);
    outb(0x3f8 + 1, 0x00);
    outb(0x3f8 + 3, 0x03);
    outb(0x3f8 + 2, 0xc7);
    outb(0x3f8 + 4, 0x0b);
}

static void serial_putc(char c) {
    while ((inb(0x3f8 + 5) & 0x20) == 0) {}
    outb(0x3f8, (u8)c);
}

int console_serial_getchar(void) {
    if ((inb(0x3f8 + 5) & 0x01) == 0) return -1;
    char c = (char)inb(0x3f8);
    if (c == '\r') return '\n';
    return c;
}

static void scroll(void) {
    if (row < 25) return;
    for (int y = 1; y < 25; y++) {
        for (int x = 0; x < 80; x++) vga[(y - 1) * 80 + x] = vga[y * 80 + x];
    }
    for (int x = 0; x < 80; x++) vga[24 * 80 + x] = ((u16)color << 8) | ' ';
    row = 24;
}

void console_init(void) {
    serial_init();
    console_clear();
}

void console_clear(void) {
    row = 0;
    col = 0;
    for (int i = 0; i < 80 * 25; i++) vga[i] = ((u16)color << 8) | ' ';
}

void console_putc(char c) {
    if (c == '\n') {
        serial_putc('\r');
        serial_putc('\n');
        col = 0;
        row++;
    } else if (c == '\r') {
        col = 0;
    } else if (c == '\b') {
        if (col > 0) {
            col--;
            vga[row * 80 + col] = ((u16)color << 8) | ' ';
            serial_putc('\b');
            serial_putc(' ');
            serial_putc('\b');
        }
    } else {
        serial_putc(c);
        vga[row * 80 + col] = ((u16)color << 8) | (u8)c;
        col++;
        if (col >= 80) {
            col = 0;
            row++;
        }
    }
    scroll();
}

void console_write(const char *s) {
    while (s && *s) console_putc(*s++);
}

void console_write_hex(u32 v) {
    const char *hex = "0123456789abcdef";
    console_write("0x");
    for (int i = 7; i >= 0; i--) console_putc(hex[(v >> (i * 4)) & 0xf]);
}

void console_write_dec(u32 v) {
    char buf[16];
    int i = 0;
    if (v == 0) {
        console_putc('0');
        return;
    }
    while (v && i < 15) {
        buf[i++] = (char)('0' + (v % 10));
        v /= 10;
    }
    while (i--) console_putc(buf[i]);
}
