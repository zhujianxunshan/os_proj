#include "idt.h"
#include "console.h"
#include "pic.h"
#include "pit.h"
#include "keyboard.h"
#include "memory.h"
#include "process.h"
#include "io.h"
#include "types.h"

typedef struct {
    u16 base_lo;
    u16 sel;
    u8 zero;
    u8 flags;
    u16 base_hi;
} __attribute__((packed)) idt_entry_t;

typedef struct {
    u16 limit;
    u32 base;
} __attribute__((packed)) idt_ptr_t;

typedef struct {
    u32 gs, fs, es, ds;
    u32 edi, esi, ebp, esp, ebx, edx, ecx, eax;
    u32 int_no, err_code;
    u32 eip, cs, eflags, useresp, ss;
} regs_t;

static idt_entry_t idt[256];
static idt_ptr_t idtp;
static volatile u32 ticks;

extern void isr0(void); extern void isr1(void); extern void isr2(void); extern void isr3(void);
extern void isr4(void); extern void isr5(void); extern void isr6(void); extern void isr7(void);
extern void isr8(void); extern void isr9(void); extern void isr10(void); extern void isr11(void);
extern void isr12(void); extern void isr13(void); extern void isr14(void); extern void isr15(void);
extern void isr16(void); extern void isr17(void); extern void isr18(void); extern void isr19(void);
extern void isr20(void); extern void isr21(void); extern void isr22(void); extern void isr23(void);
extern void isr24(void); extern void isr25(void); extern void isr26(void); extern void isr27(void);
extern void isr28(void); extern void isr29(void); extern void isr30(void); extern void isr31(void);
extern void irq0(void); extern void irq1(void); extern void syscall80(void);

void idt_set_gate(int num, void (*handler)(void), u16 sel, u8 flags) {
    u32 base = (u32)handler;
    idt[num].base_lo = base & 0xffff;
    idt[num].base_hi = (base >> 16) & 0xffff;
    idt[num].sel = sel;
    idt[num].zero = 0;
    idt[num].flags = flags;
}

void idt_init(void) {
    idtp.limit = sizeof(idt) - 1;
    idtp.base = (u32)&idt;
    for (int i = 0; i < 256; i++) idt_set_gate(i, isr0, 0x08, 0x8e);

    void (*isrs[32])(void) = {
        isr0,isr1,isr2,isr3,isr4,isr5,isr6,isr7,isr8,isr9,isr10,isr11,isr12,isr13,isr14,isr15,
        isr16,isr17,isr18,isr19,isr20,isr21,isr22,isr23,isr24,isr25,isr26,isr27,isr28,isr29,isr30,isr31
    };
    for (int i = 0; i < 32; i++) idt_set_gate(i, isrs[i], 0x08, 0x8e);
    idt_set_gate(32, irq0, 0x08, 0x8e);
    idt_set_gate(33, irq1, 0x08, 0x8e);
    idt_set_gate(0x80, syscall80, 0x08, 0xee);

    __asm__ volatile ("lidt %0" : : "m"(idtp));
}

void isr_handler(regs_t *r) {
    console_write("\nEXCEPTION ");
    console_write_dec(r->int_no);
    console_write(" err=");
    console_write_hex(r->err_code);
    console_write(" eip=");
    console_write_hex(r->eip);
    console_write(" cs=");
    console_write_hex(r->cs);
    if (r->int_no == 14) {
        u32 cr2;
        __asm__ volatile ("mov %%cr2, %0" : "=r"(cr2));
        console_write(" page=");
        console_write_hex(cr2);
        console_write(" demand-page mapped\n");
        paging_map(cr2 & 0xfffff000, (u32)page_alloc(), 0x3);
        return;
    }
    console_write("\nSystem halted.\n");
    for (;;) hlt();
}

void irq_handler(regs_t *r) {
    if (r->int_no == 32) {
        ticks++;
        if ((ticks % 1) == 0) process_yield();
    } else if (r->int_no == 33) {
        keyboard_init();
    }
    pic_eoi((int)r->int_no - 32);
}

u32 timer_ticks(void) {
    return ticks;
}
