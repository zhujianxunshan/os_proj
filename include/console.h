#ifndef AOS_CONSOLE_H
#define AOS_CONSOLE_H

#include "types.h"

void console_init(void);
void console_clear(void);
void console_putc(char c);
void console_write(const char *s);
void console_write_hex(u32 v);
void console_write_dec(u32 v);
int console_serial_getchar(void);

#endif
