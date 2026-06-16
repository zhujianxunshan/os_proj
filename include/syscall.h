#ifndef AOS_SYSCALL_H
#define AOS_SYSCALL_H

#include "types.h"

enum {
    SYS_WRITE = 1,
    SYS_EXIT = 2,
    SYS_FORK = 3,
    SYS_EXEC = 4,
    SYS_PS = 5,
    SYS_SLEEP = 6,
};

void syscall_init(void);
u32 syscall_dispatch(u32 num, u32 a, u32 b, u32 c, u32 d);

#endif
