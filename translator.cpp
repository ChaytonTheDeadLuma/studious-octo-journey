#include "translator.hpp"
#include <sstream>
#include <iomanip>

namespace {
unsigned op(std::uint32_t x) { return (x >> 26) & 0x3f; }
unsigned rs(std::uint32_t x) { return (x >> 21) & 31; }
unsigned rt(std::uint32_t x) { return (x >> 16) & 31; }
unsigned rd(std::uint32_t x) { return (x >> 11) & 31; }
unsigned shamt(std::uint32_t x) { return (x >> 6) & 31; }
unsigned funct(std::uint32_t x) { return x & 63; }
std::int32_t simm(std::uint32_t x) { return static_cast<std::int16_t>(x & 0xffff); }

bool map_reg(unsigned mips, unsigned &arm) {
    // Prototype mapping: MIPS r1..r14 -> ARM r1..r14; MIPS r0 -> ARM r0.
    // r15 is reserved as the ARM program counter and cannot be mapped.
    if (mips > 14) return false;
    arm = mips;
    return true;
}

// ARM data-processing encoding, immediate/register operand forms.
// cond=AL, I=0, opcode, S=0, Rn, Rd, Operand2.
std::uint32_t arm_dp(unsigned opcode, unsigned rn, unsigned rd_, unsigned rm) {
    return 0xE0000000u | ((opcode & 15u) << 21) |
           ((rn & 15u) << 16) | ((rd_ & 15u) << 12) | (rm & 15u);
}
}

std::string describe_mips(std::uint32_t x) {
    std::ostringstream s;
    const unsigned o = op(x), a = rs(x), b = rt(x), d = rd(x), f = funct(x);
    if (o == 0) {
        const char *name = nullptr;
        switch (f) {
            case 0x21: name = "ADDU"; break;
            case 0x23: name = "SUBU"; break;
            case 0x24: name = "AND"; break;
            case 0x25: name = "OR"; break;
            case 0x26: name = "XOR"; break;
            case 0x00: name = "SLL"; break;
            case 0x02: name = "SRL"; break;
            case 0x08: name = "JR"; break;
            default: break;
        }
        if (!name) return "SPECIAL (unsupported function)";
        s << name << " rs=" << a << " rt=" << b << " rd=" << d
          << " shamt=" << shamt(x);
        return s.str();
    }
    if (o == 0x09) s << "ADDIU";
    else if (o == 0x0d) s << "ORI";
    else if (o == 0x0f) s << "LUI";
    else return "opcode unsupported";
    s << " rs=" << a << " rt=" << b << " imm=" << simm(x);
    return s.str();
}

Translation translate_mips_to_arm(std::uint32_t x) {
    Translation out{false, 0, describe_mips(x), ""};
    const unsigned o = op(x), a = rs(x), b = rt(x), d = rd(x), f = funct(x);
    unsigned ar = 0, br = 0, dr = 0;

    if (o == 0) {
        if (f == 0x08) {
            out.error = "JR requires block/link handling; recognized but not emitted";
            return out;
        }
        if (f == 0x00 || f == 0x02) {
            if (!map_reg(b, br) || !map_reg(d, dr)) {
                out.error = "register outside prototype mapping";
                return out;
            }
            // ARM MOV Rd, Rm, LSL/LSR #shift.
            const unsigned type = (f == 0x00) ? 0u : 1u;
            out.arm_word = 0xE1A00000u | (dr << 12) |
                           ((shamt(x) & 31u) << 7) | (type << 5) | br;
            out.supported = true;
            return out;
        }
        if (f == 0x21 || f == 0x23 || f == 0x24 || f == 0x25 || f == 0x26) {
            if (!map_reg(a, ar) || !map_reg(b, br) || !map_reg(d, dr)) {
                out.error = "register outside prototype mapping";
                return out;
            }
            unsigned armop = 0;
            switch (f) {
                case 0x21: armop = 4; break;  // ADD
                case 0x23: armop = 2; break;  // SUB
                case 0x24: armop = 0; break;  // AND
                case 0x25: armop = 12; break; // ORR
                case 0x26: armop = 1; break;  // EOR
            }
            out.arm_word = arm_dp(armop, ar, dr, br);
            out.supported = true;
            return out;
        }
    }

    if (o == 0x09 || o == 0x0d) {
        if (!map_reg(a, ar) || !map_reg(b, br)) {
            out.error = "register outside prototype mapping";
            return out;
        }
        const std::uint32_t imm = static_cast<std::uint16_t>(x & 0xffff);
        if (o == 0x09) {
            // ARM immediate encoding is rotated 8-bit; this subset only accepts <=255.
            const std::int32_t value = simm(x);
            if (value < 0 || value > 255) {
                out.error = "ADDIU immediate not representable by this Beta 0.1 encoder";
                return out;
            }
            out.arm_word = 0xE2800000u | (ar << 16) | (br << 12) |
                           static_cast<std::uint32_t>(value);
        } else {
            if (imm > 255) {
                out.error = "ORI immediate not representable by this Beta 0.1 encoder";
                return out;
            }
            out.arm_word = 0xE3800000u | (ar << 16) | (br << 12) | imm;
        }
        out.supported = true;
        return out;
    }

    if (o == 0x0f) {
        if (!map_reg(b, br)) {
            out.error = "register outside prototype mapping";
            return out;
        }
        const std::uint32_t imm = static_cast<std::uint16_t>(x & 0xffff);
        // MOVW-like synthesis is not available in ARMv6; emit MOV only for 8-bit values.
        if (imm > 255) {
            out.error = "LUI requires multi-instruction constant synthesis; deferred";
            return out;
        }
        out.arm_word = 0xE3A00000u | (br << 12) | (imm & 0xff);
        out.supported = true;
        return out;
    }

    out.error = "instruction not implemented in Beta 0.1";
    return out;
}
