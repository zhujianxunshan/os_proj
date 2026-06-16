#ifndef AOS_IDT_H
#define AOS_IDT_H

void idt_init(void);
void idt_set_gate(int num, void (*handler)(void), unsigned short sel, unsigned char flags);

#endif
