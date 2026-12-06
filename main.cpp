#include "translator.hpp"
#include <cstdio>
#include <cstdint>

int main() {
    // MIPS test words:
    // addu r3,r1,r2 ; subu r4,r3,r2 ; and r5,r1,r2 ;
    // or r6,r1,r2 ; xor r7,r1,r2 ; addiu r8,r1,12
    const std::uint32_t program[] = {
        0x00221821u, 0x00622023u, 0x00222824u,
        0x00223025u, 0x00223826u, 0x2428000Cu,
        0x3449002Au, 0x00025080u
    };
    for (unsigned i = 0; i < sizeof(program)/sizeof(program[0]); ++i) {
        Translation t = translate_mips_to_arm(program[i]);
        std::printf("%02u  MIPS %08X  %-38s ", i, program[i], t.description.c_str());
        if (t.supported) std::printf("ARM %08X\n", t.arm_word);
        else std::printf("UNSUPPORTED: %s\n", t.error.c_str());
    }
    return 0;
}
