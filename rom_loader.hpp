#pragma once
#include <cstdint>
#include <string>

enum class RomByteOrder {
    Z64_BIG_ENDIAN,
    V64_BYTE_SWAPPED,
    N64_WORD_SWAPPED,
    UNKNOWN
};

struct RomInfo {
    bool opened;
    bool valid_header;
    std::uint64_t file_size;
    RomByteOrder byte_order;
    std::uint32_t clock_rate;
    std::uint32_t entry_point;
    std::uint32_t release;
    std::uint8_t cartridge_id[2];
    std::string error;
};

// Reads only the first 64 bytes; it does not copy the whole ROM into RAM.
RomInfo inspect_n64_rom(const char *path);
const char *byte_order_name(RomByteOrder order);
