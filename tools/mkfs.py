#!/usr/bin/env python3
import json
import struct
import sys
from pathlib import Path

MAGIC = b"AOSFS1\0\0"
MAX_FILE = 65536

def main() -> None:
    if len(sys.argv) != 3:
        raise SystemExit("usage: mkfs.py manifest.json fs.img")
    manifest = json.loads(Path(sys.argv[1]).read_text())
    out = bytearray(MAGIC)
    out += struct.pack("<I", len(manifest))
    data_blocks = bytearray()
    offset = 0
    for path, text in manifest.items():
        data = text.encode()
        if len(data) > MAX_FILE:
            raise SystemExit(f"{path}: file exceeds 64KB")
        name = path.encode()[:63]
        out += name + b"\0" * (64 - len(name))
        out += struct.pack("<II", offset, len(data))
        data_blocks += data
        offset += len(data)
    out += data_blocks
    Path(sys.argv[2]).write_bytes(out)
    print(f"mkfs: {len(manifest)} files -> {sys.argv[2]}")

if __name__ == "__main__":
    main()
