# AOS 设计方案

## 目标

AOS 是一个用于课程展示的 32 位 x86 教学内核。它通过自写 boot sector 在 QEMU 中启动，进入保护模式后运行 C 内核，并提供中断、内存、进程、RAMFS、系统调用和 shell 的闭环演示。

## 模块

1. 启动模块

- BIOS 加载 512 字节 boot sector。
- boot sector 使用 `int 13h` 读取内核到 `0x10000`。
- 初始化平坦 GDT，设置栈，进入保护模式并跳转内核入口。
- 串口输出启动阶段日志。

2. 中断与异常

- 初始化 IDT，注册 0-31 号异常、IRQ0 时钟、IRQ1 键盘、`int 0x80` 系统调用。
- PIC 重映射到 `0x20-0x2f`。
- PIT 设为 100Hz。
- 缺页异常演示按需映射一页。

3. 内存管理

- 管理 4MB 物理内存，页大小 4KB。
- 位图式页框分配器。
- 内核堆 `kmalloc/kfree`，支持释放后合并重用。
- 初始化一级页表，启用分页。

4. 进程管理

- PCB 包含 pid、ppid、状态、时间片、入口函数。
- 支持 ready/running/blocked/zombie 状态定义。
- 提供 FCFS 风格演示执行和 RR 时间片接口。
- `ps` 可查看进程表。

5. 文件系统

- RAMFS 支持最多 128 个文件，单文件容量上限 64KB。
- 支持 create/read/write/delete/list。
- 路径以字符串保存，支持多级路径形式，例如 `/usr/demo/info`。
- `tools/mkfs.py` 可按 manifest 生成简化 FS 镜像。

6. Shell 与用户程序

- Shell 命令：`help`、`ls`、`cat`、`echo`、`write`、`rm`、`ps`、`mem`、`clear`。
- 当前用户程序加载为教学级模拟入口，ELF 解析接口尚未完整落地。

## 演示方式

```sh
make run
```

启动后输入：

```text
help
ls
cat /etc/motd
write /tmp/a hello
cat /tmp/a
ps
mem
```
