Import("env")
import os
import struct

UF2_MAGIC_START0 = 0x0A324655
UF2_MAGIC_START1 = 0x9E5D5157
UF2_MAGIC_END    = 0x0AB16F30
UF2_FLAG_FAMILY  = 0x00002000
NRF52840_FAMILY  = 0xADA52840

def parse_intel_hex(hex_path):
    blocks = {}
    upper = 0
    with open(hex_path, "r", encoding="ascii") as f:
        for line in f:
            line = line.strip()
            if not line.startswith(":"):
                continue
            byte_count = int(line[1:3], 16)
            addr = int(line[3:7], 16)
            rec_type = int(line[7:9], 16)
            data = bytes.fromhex(line[9:9 + byte_count * 2])
            if rec_type == 0x00:
                base = upper + addr
                for i, b in enumerate(data):
                    blocks[base + i] = b
            elif rec_type == 0x02:
                upper = int.from_bytes(data, "big") << 4
            elif rec_type == 0x04:
                upper = int.from_bytes(data, "big") << 16
            elif rec_type == 0x01:
                break
    return blocks

def make_uf2(source, target, env):
    build_dir = env.subst("$BUILD_DIR")
    hex_path = os.path.join(build_dir, "firmware.hex")
    uf2_path = os.path.join(build_dir, "zeopad_v3_airvia.uf2")
    if not os.path.exists(hex_path):
        print("[hex2uf2] firmware.hex not found, skipping UF2 generation")
        return

    mem = parse_intel_hex(hex_path)
    if not mem:
        return

    # Group into 256-byte aligned pages
    pages = {}
    for addr, val in mem.items():
        page_addr = addr & ~0xFF
        if page_addr not in pages:
            pages[page_addr] = bytearray([0xFF] * 256)
        pages[page_addr][addr & 0xFF] = val

    sorted_addrs = sorted(pages.keys())
    num_blocks = len(sorted_addrs)

    with open(uf2_path, "wb") as out:
        for idx, page_addr in enumerate(sorted_addrs):
            payload = bytes(pages[page_addr])
            header = struct.pack(
                "<IIIIIIII",
                UF2_MAGIC_START0,
                UF2_MAGIC_START1,
                UF2_FLAG_FAMILY,
                page_addr,
                256,
                idx,
                num_blocks,
                NRF52840_FAMILY,
            )
            block = header + payload + bytes(476 - 256) + struct.pack("<I", UF2_MAGIC_END)
            out.write(block)

    print(f"[hex2uf2] Created {uf2_path} ({num_blocks} blocks, {num_blocks * 512} bytes)")

env.AddPostAction("$BUILD_DIR/${PROGNAME}.hex", make_uf2)
