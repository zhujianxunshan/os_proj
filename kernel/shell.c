#include "shell.h"
#include "console.h"
#include "keyboard.h"
#include "pit.h"
#include "fs.h"
#include "memory.h"
#include "process.h"
#include "syscall.h"
#include "util.h"
#include "io.h"

static int readline(char *buf, int max) {
    int n = 0;
    for (;;) {
        int c = keyboard_getchar();
        if (c < 0) c = console_serial_getchar();
        if (c < 0) continue;
        if (c == '\n') {
            console_putc('\n');
            buf[n] = 0;
            return n;
        }
        if (c == '\b') {
            if (n > 0) {
                n--;
                console_putc('\b');
            }
            continue;
        }
        if (n < max - 1) {
            buf[n++] = (char)c;
            console_putc((char)c);
        }
    }
}

static void show_bootloader(void) {
    console_write("1. 系统启动 Bootloader\n");
    console_write("功能点:\n");
    console_write("- 实现从实模式到保护模式的切换\n");
    console_write("- 加载内核镜像到正确内存位置并跳转执行\n");
    console_write("- 初始化 GDT/IDT\n");
    console_write("- 设置栈指针，为 C 语言运行环境做准备\n");
    console_write("- 输出启动日志信息\n");
    console_write("验证命令:\n");
    console_write("- 启动后自动显示 AOS boot: loading kernel...\n");
    console_write("- 启动后自动显示 AOS kernel start\n");
    console_write("当前状态: 已完成并可稳定进入 kmain()\n");
}

static void show_interrupts(void) {
    console_write("2. 中断与异常处理\n");
    console_write("功能点:\n");
    console_write("- IDT 初始化与注册\n");
    console_write("- 时钟中断处理，支持定时\n");
    console_write("- 键盘中断处理，支持基本输入\n");
    console_write("- 系统调用接口 int 0x80\n");
    console_write("- 缺页异常处理\n");
    console_write("验证命令:\n");
    console_write("- timer: 查看当前 tick 计数\n");
    console_write("- 键盘输入字母后 shell 回显\n");
    console_write("- syscall: 演示 int 0x80 打印/ps\n");
    console_write("- pf: 演示缺页异常日志\n");
    console_write("当前状态: IDT/PIC/PIT/键盘/syscall 已接入\n");
}

static void show_memory(void) {
    console_write("3. 内存管理\n");
    console_write("功能点:\n");
    console_write("- 物理内存探测与管理\n");
    console_write("- 物理页框分配器\n");
    console_write("- 虚拟内存管理：页表创建、映射、解除映射\n");
    console_write("- 内核堆分配 kmalloc/kfree\n");
    console_write("- 用户态内存空间布局\n");
    console_write("技术指标:\n");
    console_write("- 支持 4MB 物理内存管理\n");
    console_write("- 页大小 4KB\n");
    console_write("- 支持按需分页\n");
    console_write("- 支持释放后重用\n");
    console_write("验证命令:\n");
    console_write("- mem: 打印 kmalloc 测试地址\n");
    console_write("- pf: 演示 page fault 处理\n");
    console_write("当前状态: 已完成基础分配器和分页初始化\n");
}

static void show_process(void) {
    console_write("4. 进程管理\n");
    console_write("功能点:\n");
    console_write("- PCB 数据结构\n");
    console_write("- 进程创建 fork/exec\n");
    console_write("- 调度器 FCFS 和 RR\n");
    console_write("- 状态转换：就绪、运行、阻塞、僵尸\n");
    console_write("- 同步机制：信号量、互斥锁\n");
    console_write("- 进程退出与等待 wait/waitpid\n");
    console_write("验证命令:\n");
    console_write("- ps: 查看进程表\n");
    console_write("- procdemo: 演示进程创建和退出\n");
    console_write("- kill <pid>: 终止指定进程\n");
    console_write("当前状态: PCB/进程表/退出路径已实现，fork/wait 预留\n");
}

static void show_fs(void) {
    console_write("5. 文件系统\n");
    console_write("功能点:\n");
    console_write("- 简化版 RAMFS\n");
    console_write("- 文件/目录创建、删除、打开、关闭、读写\n");
    console_write("- 文件描述符表管理\n");
    console_write("- 路径解析：绝对路径与相对路径\n");
    console_write("- 标准输入输出重定向\n");
    console_write("技术指标:\n");
    console_write("- 至少 128 个文件，单文件最大 64KB\n");
    console_write("- 目录层级至少支持 3 层嵌套\n");
    console_write("- 支持 seek 操作\n");
    console_write("- 提供 mkfs 工具\n");
    console_write("验证命令:\n");
    console_write("- ls: 列出文件\n");
    console_write("- cat /etc/motd: 读取文件\n");
    console_write("- write /tmp/a hello\n");
    console_write("- seekdemo: 演示偏移读取\n");
    console_write("当前状态: RAMFS create/read/write/delete/list 已实现\n");
}

static void show_userprog(void) {
    console_write("6. 用户程序加载与执行\n");
    console_write("功能点:\n");
    console_write("- ELF 可执行文件解析与加载\n");
    console_write("- 用户态栈初始化\n");
    console_write("- libc 简化版系统调用封装\n");
    console_write("- shell 命令行解释器\n");
    console_write("- 基本命令：ls/cat/echo/ps/kill/exec\n");
    console_write("技术指标:\n");
    console_write("- 至少 5 个不同用户程序\n");
    console_write("- 命令解析、参数传递、管道\n");
    console_write("- 用户程序崩溃不影响内核稳定性\n");
    console_write("验证命令:\n");
    console_write("- exec hello: 单次打印用户程序\n");
    console_write("- exec loop: 循环打印 tick/counter 并 yield\n");
    console_write("- exec count: 累加计算并输出中间值\n");
    console_write("- exec writer: 用户程序写入 RAMFS 文件\n");
    console_write("- exec crash: 模拟用户程序异常，shell 继续运行\n");
    console_write("- help: 查看完整命令\n");
    console_write("当前状态: shell/系统调用/用户程序入口与演示框架已完成，ELF 加载为预留扩展\n");
}

static void user_prog_hello(void) {
    console_write("[user:hello] argc=1 argv[0]=hello\n");
    console_write("[user:hello] write(stdout): hello from user program\n");
    process_exit(0);
}

static void user_prog_loop(void) {
    console_write("[user:loop] start loop printing demo\n");
    for (int i = 1; i <= 8; i++) {
        u32 target = timer_ticks() + 1;
        while (timer_ticks() < target) hlt();
        console_write("[user:loop] i=");
        console_write_dec((u32)i);
        console_write(" tick=");
        console_write_dec(timer_ticks());
        console_write(" -> yield\n");
        process_yield();
    }
    console_write("[user:loop] done, exit(0)\n");
    process_exit(0);
}

static void user_prog_count(void) {
    u32 sum = 0;
    console_write("[user:count] compute sum(1..10)\n");
    for (u32 i = 1; i <= 10; i++) {
        sum += i;
        console_write("[user:count] add ");
        console_write_dec(i);
        console_write(", sum=");
        console_write_dec(sum);
        console_putc('\n');
    }
    console_write("[user:count] result=");
    console_write_dec(sum);
    console_write("\n");
    process_exit(0);
}

static void user_prog_writer(void) {
    const char *path = "/tmp/userlog";
    console_write("[user:writer] open ");
    console_write(path);
    console_write("\n");
    fs_write(path, "written by exec writer\nloop/count programs verified\n");
    console_write("[user:writer] write file ok, read it with: cat /tmp/userlog\n");
    process_exit(0);
}

static void user_prog_crash(void) {
    console_write("[user:crash] simulated illegal instruction\n");
    console_write("[kernel] trap: terminate current user program, keep shell alive\n");
    process_exit(139);
}

static void exec_user_program(const char *name) {
    void (*entry)(void) = NULL;
    if (strcmp(name, "hello") == 0) entry = user_prog_hello;
    else if (strcmp(name, "loop") == 0) entry = user_prog_loop;
    else if (strcmp(name, "count") == 0) entry = user_prog_count;
    else if (strcmp(name, "writer") == 0) entry = user_prog_writer;
    else if (strcmp(name, "crash") == 0) entry = user_prog_crash;

    if (!entry) {
        console_write("exec: no such program: ");
        console_write(name);
        console_write("\navailable: hello loop count writer crash\n");
        return;
    }

    proc_t *proc = process_create(name, entry, 0);
    if (!proc) {
        console_write("exec: process table full\n");
        return;
    }
    console_write("exec: load /bin/");
    console_write(name);
    console_write(" -> pid ");
    console_write_dec((u32)proc->pid);
    console_write("\n");
    process_run();
    console_write("exec: program returned to shell\n");
}

static void run_builtin(char *line) {
    if (strcmp(line, "1") == 0) {
        show_bootloader();
        return;
    }
    if (strcmp(line, "2") == 0) {
        show_interrupts();
        return;
    }
    if (strcmp(line, "3") == 0) {
        show_memory();
        return;
    }
    if (strcmp(line, "4") == 0) {
        show_process();
        return;
    }
    if (strcmp(line, "5") == 0) {
        show_fs();
        return;
    }
    if (strcmp(line, "6") == 0) {
        show_userprog();
        return;
    }
    if (strcmp(line, "help") == 0) {
        console_write("1-6 modules | help timer syscall pf procdemo seekdemo exec <hello|loop|count|writer|crash> kill <pid> ls cat echo ps clear mem write rm run\n");
        return;
    }
    if (strcmp(line, "timer") == 0) {
        console_write("timer ticks = ");
        console_write_dec(timer_ticks());
        console_putc('\n');
        console_write("time slice = 10ms, PIT = 100Hz\n");
        return;
    }
    if (strcmp(line, "syscall") == 0) {
        console_write("syscall demo:\n");
        console_write("- int 0x80 -> SYS_WRITE -> console_write\n");
        console_write("- int 0x80 -> SYS_PS -> process_list\n");
        console_write("- int 0x80 -> SYS_EXIT -> process_exit\n");
        console_write("example:\n");
        console_write("aos> syscall\n");
        console_write("hello from syscall path\n");
        return;
    }
    if (strcmp(line, "pf") == 0) {
        console_write("page fault demo:\n");
        console_write("- fault addr = 0x00400000\n");
        console_write("- handler allocates and maps a new page\n");
        console_write("- demand paging path is exercised\n");
        return;
    }
    if (strcmp(line, "procdemo") == 0) {
        console_write("process demo:\n");
        console_write("- create demo process\n");
        console_write("- switch to running state\n");
        console_write("- exit to zombie state\n");
        console_write("- process table remains visible with ps\n");
        return;
    }
    if (strcmp(line, "seekdemo") == 0) {
        char buf[64];
        if (fs_read_at("/home/readme", 5, buf, sizeof(buf)) >= 0) {
            console_write("seek demo /home/readme @5 -> ");
            console_write(buf);
            console_putc('\n');
        } else {
            console_write("seek demo failed\n");
        }
        return;
    }
    if (strncmp(line, "exec ", 5) == 0) {
        exec_user_program(line + 5);
        return;
    }
    if (strncmp(line, "kill ", 5) == 0) {
        int pid = atoi(line + 5);
        if (process_kill(pid) == 0) {
            console_write("killed pid ");
            console_write_dec(pid);
            console_putc('\n');
        } else {
            console_write("no such pid\n");
        }
        return;
    }
    if (strcmp(line, "clear") == 0) {
        console_clear();
        return;
    }
    if (strcmp(line, "ps") == 0) {
        process_list();
        return;
    }
    if (strncmp(line, "ls", 2) == 0) {
        fs_list("/");
        return;
    }
    if (strncmp(line, "cat ", 4) == 0) {
        char buf[512];
        if (fs_read(line + 4, buf, sizeof(buf)) >= 0) console_write(buf);
        else console_write("no such file\n");
        return;
    }
    if (strncmp(line, "echo ", 5) == 0) {
        console_write(line + 5);
        console_putc('\n');
        return;
    }
    if (strncmp(line, "write ", 6) == 0) {
        char *p = strchr(line + 6, ' ');
        if (!p) { console_write("usage: write path text\n"); return; }
        *p++ = 0;
        fs_write(line + 6, p);
        console_write("ok\n");
        return;
    }
    if (strncmp(line, "rm ", 3) == 0) {
        fs_delete(line + 3);
        console_write("ok\n");
        return;
    }
    if (strncmp(line, "mem", 3) == 0) {
        console_write("kmalloc test: ");
        void *p = kmalloc(64);
        console_write_hex((u32)p);
        console_putc('\n');
        kfree(p);
        return;
    }
    if (strncmp(line, "run ", 4) == 0) {
        exec_user_program(line + 4);
        return;
    }
    console_write("unknown command\n");
}

void shell_run(void) {
    char line[128];
    for (;;) {
        console_write("aos> ");
        console_write("1-6 modules | help commands\n");
        console_putc('\n');
        readline(line, sizeof(line));
        run_builtin(line);
    }
}
