#include "syscall.h"
#include "console.h"
#include "process.h"
#include "fs.h"
#include "util.h"

u32 syscall_dispatch(u32 num, u32 a, u32 b, u32 c, u32 d) {
    (void)b; (void)c; (void)d;
    switch (num) {
    case SYS_WRITE:
        console_write((const char *)a);
        return 0;
    case SYS_EXIT:
        process_exit((int)a);
        return 0;
    case SYS_PS:
        process_list();
        return 0;
    case SYS_EXEC:
        console_write("exec not wired in userland loader yet\n");
        return 0;
    case SYS_SLEEP:
        for (volatile u32 i = 0; i < a * 10000; i++) {}
        return 0;
    default:
        return (u32)-1;
    }
}

void syscall_init(void) {
}

u32 syscall_entry(u32 num, u32 a, u32 b, u32 c, u32 d) {
    return syscall_dispatch(num, a, b, c, d);
}
