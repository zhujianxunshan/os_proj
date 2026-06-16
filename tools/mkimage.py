#!/usr/bin/env python3
import sys
from pathlib import Path

SECTOR = 512
KERNEL_SECTORS = 63

def pad(data: bytes, size: int) -> bytes:
    if len(data) > size:
        raise SystemExit(f"file too large: {len(data)} > {size}")
    return data + b"\0" * (size - len(data))

def main() -> None:
    if len(sys.argv) != 4:
        raise SystemExit("usage: mkimage.py boot.bin kernel.bin aos.img")
    boot = Path(sys.argv[1]).read_bytes()
    kernel = Path(sys.argv[2]).read_bytes()
    if len(boot) != SECTOR:
        raise SystemExit(f"boot sector must be 512 bytes, got {len(boot)}")
    image = boot + pad(kernel, KERNEL_SECTORS * SECTOR)
    image += b"\0" * (1440 * SECTOR - len(image))
    Path(sys.argv[3]).write_bytes(image)
    print(f"image: {sys.argv[3]} kernel={len(kernel)} bytes")

if __name__ == "__main__":
    main()
