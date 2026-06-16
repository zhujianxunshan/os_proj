#include "console.h"
#include "gdt.h"
#include "idt.h"
#include "pic.h"
#include "pit.h"
#include "keyboard.h"
#include "memory.h"
#include "process.h"
#include "fs.h"
#include "syscall.h"
#include "shell.h"
#include "io.h"

void user_demo(void) {
    console_write("[user] hello from a simulated user process\n");
}

void kmain(void) {
    console_init();
    console_write("AOS kernel start\n");
    /* Bootloader already installed a flat 32-bit GDT. */
    idt_init();
    pic_init();
    pit_init(100);
    syscall_init();
    sti();
    memory_init(4 * 1024 * 1024);
    paging_init();
    fs_init();
    process_init();
    process_create("demo", user_demo, 0);
    console_write("init done\n");
    shell_run();
}
