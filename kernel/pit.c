#include "pit.h"
#include "io.h"

void pit_init(unsigned int hz) {
    unsigned int div = 1193180 / hz;
    outb(0x43, 0x36);
    outb(0x40, div & 0xff);
    outb(0x40, (div >> 8) & 0xff);
}
