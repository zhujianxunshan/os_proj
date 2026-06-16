.section .entry, "ax"
.global _start
.extern kmain
.extern __bss_start
.extern __bss_end

_start:
    cld
    movl $0x90000, %esp
    xorl %ebp, %ebp

    movl $__bss_start, %edi
    movl $__bss_end, %ecx
    subl %edi, %ecx
    xorl %eax, %eax
    rep stosb

    call kmain
1:
    hlt
    jmp 1b

.section .bss
.align 16
kernel_stack:
    .skip 16384
kernel_stack_top:
