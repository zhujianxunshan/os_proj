# AOS: 教学型 32 位 x86 操作系统内核

AOS 是一个从零实现的 32 位 x86 教学内核，可在 QEMU 中启动运行。项目覆盖操作系统课程常见验收模块：bootloader、保护模式、中断与异常、内存管理、进程管理、RAMFS 文件系统、系统调用、shell 和用户程序演示。

项目目标不是构建生产级 OS，而是提供一个结构清晰、可编译、可运行、可展示的教学闭环。

## 功能概览

| 模块 | 实现内容 |
| --- | --- |
| Bootloader | 自写 512 字节 boot sector，BIOS 启动，读取内核，进入保护模式并跳转 C 内核 |
| GDT / IDT / PIC / PIT | 平坦 GDT，IDT 异常入口，PIC 重映射，100Hz PIT 时钟 |
| 中断与异常 | CPU 异常、键盘 IRQ、时钟 IRQ、`int 0x80` 系统调用入口、缺页异常演示 |
| 控制台 | VGA 文本输出与串口日志，QEMU `-serial stdio` 可查看运行输出 |
| 内存管理 | 4KB 页框位图、`kmalloc/kfree`、释放后合并重用、分页初始化、按需映射示例 |
| 进程管理 | PCB、pid/ppid、ready/running/zombie 状态、演示调度入口、RR 时间片接口 |
| 文件系统 | RAMFS，最多 128 个文件，单文件 64KB，支持创建、删除、读写、列目录 |
| 系统调用 | `int 0x80` syscall 框架，支持 shell 与用户程序演示 |
| Shell | `help`、`ls`、`cat`、`write`、`rm`、`ps`、`mem`、`clear`、`exec` 等命令 |
| 用户程序演示 | `exec hello`、`exec loop`、`exec count`、`exec writer`、`exec crash` |

## 目录结构

```text
.
├── boot/              # boot sector 与 boot 链接脚本
├── include/           # 内核头文件
├── kernel/            # 内核主体：中断、内存、进程、文件系统、shell 等
├── rootfs/            # RAMFS manifest 示例
├── tools/             # 镜像与文件系统生成工具
├── docs/              # 设计文档、课程报告和可视化展示页
├── Makefile           # 构建、运行、调试入口
└── README.md
```

## 环境依赖

需要以下工具：

- `clang`
- `lld` 或 `ld.lld`
- `llvm-objcopy`
- `python3`
- `qemu-system-x86_64` 或 `qemu-system-i386`

macOS 可以使用 Homebrew 安装：

```sh
brew install llvm qemu
```

Ubuntu / Debian 可以使用：

```sh
sudo apt-get update
sudo apt-get install -y clang lld llvm qemu-system-x86 python3 make
```

## 构建与运行

构建系统镜像：

```sh
make
```

运行 QEMU：

```sh
make run
```

调试模式会启动 QEMU 并等待 GDB 连接：

```sh
make debug
```

清理构建产物：

```sh
make clean
```

构建成功后会生成：

```text
build/aos.img
```

## Shell 演示命令

启动后可以在 shell 中输入：

```text
help
timer
syscall
pf
procdemo
seekdemo
ls
cat /etc/motd
write /tmp/a hello
cat /tmp/a
exec hello
exec loop
exec count
exec writer
cat /tmp/userlog
exec crash
ps
mem
clear
```

输入 `1` 到 `6` 可以分别展开六大验收模块说明：

```text
1  系统启动 Bootloader
2  中断与异常处理
3  内存管理
4  进程管理
5  文件系统
6  用户程序加载与执行
```

## RAMFS 示例

`rootfs/manifest.json` 描述了预置文件：

```json
{
  "/etc/motd": "AOS RAMFS ready\\n",
  "/home/readme": "type help for commands\\n",
  "/bin/hello": "hello from user program\\n",
  "/bin/echo": "echo user program\\n",
  "/usr/demo/info": "three-level directory path demo\\n"
}
```

可以使用 `tools/mkfs.py` 从 manifest 生成简化文件系统镜像：

```sh
python3 tools/mkfs.py rootfs/manifest.json rootfs.img
```

当前内核侧 RAMFS 已支持基本路径、读写和删除；manifest 工具用于展示镜像格式和后续扩展方向。

## 可视化展示

直接打开：

```text
docs/visualization.html
```

也可以启动本地静态服务器：

```sh
python3 -m http.server 8123 --directory .
```

然后访问：

```text
http://127.0.0.1:8123/docs/visualization.html
```

页面提供六大模块验收可视化，可点击 1-6 或输入数字查看功能点、技术指标、运行例子和代码证据。

## 设计文档

- [`docs/design.md`](docs/design.md): 模块设计概览
- [`docs/aos_report.pdf`](docs/aos_report.pdf): 项目报告
- [`docs/team_module_report.pdf`](docs/team_module_report.pdf): 模块分工与说明
- [`docs/visualization.html`](docs/visualization.html): 交互式可视化展示

## 当前限制与扩展点

这是教学级内核，重点是展示完整 OS 链路。以下能力已经预留接口，但没有做成生产级实现：

- ELF 用户程序完整加载
- 真实 ring3 用户态隔离
- 完整 `fork/exec/wait/waitpid`
- 文件描述符表和标准 IO 重定向的完整实现
- 多级页表和更大物理内存管理
- 完整调度器与同步原语

这些点适合作为后续课程扩展或实验报告中的改进方向。

## 验证记录

当前版本已在 macOS 上通过：

```sh
make clean all
```

并成功生成 `build/aos.img`。运行依赖 QEMU，建议通过 `make run` 进行交互式验收。
