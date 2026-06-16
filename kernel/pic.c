#include "pic.h"
#include "io.h"

void pic_init(void) {
    u8 a1 = inb(0x21);
    u8 a2 = inb(0xa1);

    outb(0x20, 0x11); io_wait();
    outb(0xa0, 0x11); io_wait();
    outb(0x21, 0x20); io_wait();
    outb(0xa1, 0x28); io_wait();
    outb(0x21, 0x04); io_wait();
    outb(0xa1, 0x02); io_wait();
    outb(0x21, 0x01); io_wait();
    outb(0xa1, 0x01); io_wait();

    outb(0x21, a1 & ~0x03);
    outb(0xa1, a2);
}

void pic_eoi(int irq) {
    if (irq >= 8) outb(0xa0, 0x20);
    outb(0x20, 0x20);
}
