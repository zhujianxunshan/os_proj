BUILD := build
CC := clang
LLD := $(shell command -v ld.lld 2>/dev/null || command -v lld 2>/dev/null || test -x /opt/homebrew/Cellar/emscripten/5.0.5/libexec/llvm/bin/lld && echo /opt/homebrew/Cellar/emscripten/5.0.5/libexec/llvm/bin/lld)
OBJCOPY := $(shell command -v llvm-objcopy 2>/dev/null || test -x /opt/homebrew/Cellar/emscripten/5.0.5/libexec/llvm/bin/llvm-objcopy && echo /opt/homebrew/Cellar/emscripten/5.0.5/libexec/llvm/bin/llvm-objcopy)
QEMU := $(shell command -v qemu-system-x86_64 2>/dev/null || command -v qemu-system-i386 2>/dev/null || echo qemu-system-x86_64)

CFLAGS := --target=i386-elf -m32 -march=i386 -ffreestanding -fno-stack-protector -fno-pic -fno-pie -nostdinc -Iinclude -Ikernel -Wall -Wextra -O2
ASFLAGS := --target=i386-elf -m32 -ffreestanding -c
LDFLAGS := -flavor gnu -m elf_i386 --image-base=0 -T kernel/linker.ld -nostdlib

KERNEL_C := $(wildcard kernel/*.c)
KERNEL_S := kernel/start.S kernel/interrupts.S
KERNEL_OBJS := $(patsubst kernel/%.c,$(BUILD)/kernel/%.o,$(KERNEL_C)) $(patsubst kernel/%.S,$(BUILD)/kernel/%.o,$(KERNEL_S))

.PHONY: all clean run debug check-tools

all: $(BUILD)/aos.img

check-tools:
	@test -n "$(LLD)" || (echo "missing ld.lld/lld; install LLVM" && exit 1)
	@test -n "$(OBJCOPY)" || (echo "missing llvm-objcopy; install LLVM" && exit 1)

$(BUILD):
	mkdir -p $(BUILD)/kernel

$(BUILD)/boot.o: boot/boot.S | $(BUILD)
	$(CC) $(ASFLAGS) $< -o $@

$(BUILD)/boot.bin: $(BUILD)/boot.o check-tools
	$(LLD) -flavor gnu -m elf_i386 --image-base=0 -T boot/linker.ld -nostdlib -o $(BUILD)/boot.elf $<
	$(OBJCOPY) -O binary -j .boot $(BUILD)/boot.elf $@

$(BUILD)/kernel/%.o: kernel/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/kernel/%.o: kernel/%.S | $(BUILD)
	$(CC) $(ASFLAGS) -Iinclude $< -o $@

$(BUILD)/kernel.elf: $(KERNEL_OBJS) kernel/linker.ld check-tools
	$(LLD) $(LDFLAGS) -o $@ $(KERNEL_OBJS)

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf check-tools
	$(OBJCOPY) -O binary $< $@

$(BUILD)/aos.img: $(BUILD)/boot.bin $(BUILD)/kernel.bin
	python3 tools/mkimage.py $(BUILD)/boot.bin $(BUILD)/kernel.bin $@

run: all
	$(QEMU) -drive format=raw,file=$(BUILD)/aos.img -serial stdio -no-reboot -no-shutdown

debug: all
	$(QEMU) -drive format=raw,file=$(BUILD)/aos.img -serial stdio -no-reboot -no-shutdown -S -s

clean:
	rm -rf $(BUILD)
