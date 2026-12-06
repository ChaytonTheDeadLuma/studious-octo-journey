#include "rom_loader.hpp"
#include <cstdio>
#include <cstring>

namespace {
std::uint32_t read_be32(const unsigned char *p) {
    return (static_cast<std::uint32_t>(p[0]) << 24) |
           (static_cast<std::uint32_t>(p[1]) << 16) |
           (static_cast<std::uint32_t>(p[2]) << 8) |
           static_cast<std::uint32_t>(p[3]);
}
}

const char *byte_order_name(RomByteOrder order) {
    switch (order) {
        case RomByteOrder::Z64_BIG_ENDIAN: return "z64 (big-endian)";
        case RomByteOrder::V64_BYTE_SWAPPED: return "v64 (byte-swapped)";
        case RomByteOrder::N64_WORD_SWAPPED: return "n64 (word-swapped)";
        default: return "unknown";
    }
}

RomInfo inspect_n64_rom(const char *path) {
    RomInfo info{};
    info.opened = false;
    info.valid_header = false;
    info.file_size = 0;
    info.byte_order = RomByteOrder::UNKNOWN;

    FILE *file = std::fopen(path, "rb");
    if (!file) {
        info.error = "Could not open ROM. Check the SD path and filename.";
        return info;
    }
    info.opened = true;

    if (std::fseek(file, 0, SEEK_END) != 0) {
        info.error = "Could not seek within ROM file.";
        std::fclose(file);
        return info;
    }
    const long end = std::ftell(file);
    if (end < 0) {
        info.error = "Could not determine ROM size.";
        std::fclose(file);
        return info;
    }
    info.file_size = static_cast<std::uint64_t>(end);
    if (info.file_size < 0x40) {
        info.error = "File is too small to contain an N64 ROM header.";
        std::fclose(file);
        return info;
    }
    if (std::fseek(file, 0, SEEK_SET) != 0) {
        info.error = "Could not rewind ROM file.";
        std::fclose(file);
        return info;
    }

    unsigned char h[0x40];
    if (std::fread(h, 1, sizeof(h), file) != sizeof(h)) {
        info.error = "Could not read the complete N64 header.";
        std::fclose(file);
        return info;
    }
    std::fclose(file);

    if (h[0] == 0x80 && h[1] == 0x37 && h[2] == 0x12 && h[3] == 0x40)
        info.byte_order = RomByteOrder::Z64_BIG_ENDIAN;
    else if (h[0] == 0x37 && h[1] == 0x80 && h[2] == 0x40 && h[3] == 0x12)
        info.byte_order = RomByteOrder::V64_BYTE_SWAPPED;
    else if (h[0] == 0x40 && h[1] == 0x12 && h[2] == 0x37 && h[3] == 0x80)
        info.byte_order = RomByteOrder::N64_WORD_SWAPPED;
    else {
        info.error = "Unrecognized N64 ROM byte-order signature.";
        return info;
    }

    // Header fields below are decoded directly for standard .z64 order.
    // For swapped formats, only the signature and file size are reported in this beta.
    if (info.byte_order == RomByteOrder::Z64_BIG_ENDIAN) {
        info.clock_rate = read_be32(h + 0x04);
        info.entry_point = read_be32(h + 0x08);
        info.release = read_be32(h + 0x0C);
        info.cartridge_id[0] = h[0x3C];
        info.cartridge_id[1] = h[0x3D];
    }
    info.valid_header = true;
    return info;
}
