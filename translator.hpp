#pragma once
#include <cstdint>
#include <string>

struct Translation {
    bool supported;
    std::uint32_t arm_word;
    std::string description;
    std::string error;
};

Translation translate_mips_to_arm(std::uint32_t instruction);
std::string describe_mips(std::uint32_t instruction);
