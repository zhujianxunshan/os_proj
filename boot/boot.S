.code16
.section .boot, "ax"
.global _start

.equ KERNEL_LOAD_SEG, 0x1000
.equ KERNEL_LOAD_OFF, 0x0000
.equ KERNEL_SECTORS, 63

_start:
    cli
    xorw %ax, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %ss
    movw $0x7c00, %sp
    movb %dl, boot_drive

    call serial_init16
    movw $boot_msg, %si
    call puts16
    movw $boot_msg, %si
    call serial_puts16

    movb $0x00, %ah
    movb boot_drive, %dl
    int $0x13
    jc disk_error

    movw $KERNEL_LOAD_SEG, %ax
    movw %ax, %es
    xorw %bx, %bx
    movb $0x02, %ah
    movb $KERNEL_SECTORS, %al
    movb $0x00, %ch
    movb $0x02, %cl
    movb $0x00, %dh
    movb boot_drive, %dl
    int $0x13
    jc disk_error

    movw $pm_msg, %si
    call serial_puts16
    lgdt gdt_desc
    movl %cr0, %eax
    orl $1, %eax
    movl %eax, %cr0
    ljmp $0x08, $protected_entry

disk_error:
    movw $disk_msg, %si
    call puts16
    movw $disk_msg, %si
    call serial_puts16
1:
    hlt
    jmp 1b

puts16:
    lodsb
    testb %al, %al
    jz 1f
    movb $0x0e, %ah
    movb $0x07, %bl
    int $0x10
    jmp puts16
1:
    ret

serial_init16:
    movw $0x3f9, %dx
    movb $0x00, %al
    outb %al, %dx
    movw $0x3fb, %dx
    movb $0x80, %al
    outb %al, %dx
    movw $0x3f8, %dx
    movb $0x03, %al
    outb %al, %dx
    movw $0x3f9, %dx
    movb $0x00, %al
    outb %al, %dx
    movw $0x3fb, %dx
    movb $0x03, %al
    outb %al, %dx
    movw $0x3fa, %dx
    movb $0xc7, %al
    outb %al, %dx
    movw $0x3fc, %dx
    movb $0x0b, %al
    outb %al, %dx
    ret

serial_putc16:
    pushw %ax
1:
    movw $0x3fd, %dx
    inb %dx, %al
    testb $0x20, %al
    jz 1b
    popw %ax
    movw $0x3f8, %dx
    outb %al, %dx
    ret

serial_puts16:
    lodsb
    testb %al, %al
    jz 1f
    call serial_putc16
    jmp serial_puts16
1:
    ret

boot_drive:
    .byte 0
boot_msg:
    .asciz "AOS boot: loading kernel...\r\n"
disk_msg:
    .asciz "Disk read failed\r\n"
pm_msg:
    .asciz "AOS boot: entering protected mode\r\n"

.align 8
gdt:
    .quad 0
    .word 0xffff, 0x0000
    .byte 0x00, 0x9a, 0xcf, 0x00
    .word 0xffff, 0x0000
    .byte 0x00, 0x92, 0xcf, 0x00
gdt_end:
gdt_desc:
    .word gdt_end - gdt - 1
    .long gdt

.code32
protected_entry:
    movw $0x10, %ax
    movw %ax, %ds
    movw %ax, %es
    movw %ax, %fs
    movw %ax, %gs
    movw %ax, %ss
    movl $0x90000, %esp
    cld
    movl $0x10000, %eax
    call *%eax
1:
    hlt
    jmp 1b

.org 510
.word 0xaa55
