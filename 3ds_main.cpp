#include <3ds.h>
#include <cstdio>
#include <cstdint>
#include "translator.hpp"
#include "rom_loader.hpp"

static const char *ROM_PATH = "sdmc:/3d64/myrom.z64";

int main(int argc, char **argv) {
    (void)argc; (void)argv;
    gfxInitDefault();
    consoleInit(GFX_TOP, nullptr);

    printf("N642CTR Beta 0.1\n");
    printf("Old 3DS static recompilation prototype\n\n");
    printf("ROM: %s\n\n", ROM_PATH);

    RomInfo rom = inspect_n64_rom(ROM_PATH);
    if (!rom.opened || !rom.valid_header) {
        printf("ROM LOAD / CHECK FAILED\n%s\n\n", rom.error.c_str());
    } else {
        printf("ROM file opened successfully.\n");
        printf("Size: %llu bytes\n", (unsigned long long)rom.file_size);
        printf("Format: %s\n", byte_order_name(rom.byte_order));
        if (rom.byte_order == RomByteOrder::Z64_BIG_ENDIAN) {
            printf("Entry point: %08lX\n", (unsigned long)rom.entry_point);
            printf("Cartridge ID: %c%c\n", rom.cartridge_id[0], rom.cartridge_id[1]);
        }
        printf("\nHeader detection works; game execution is not implemented yet.\n");
        printf("The ROM is NOT loaded wholly into RAM.\n");
    }

    printf("\nTranslator self-test:\n");
    const std::uint32_t program[] = {
        0x00221821u, 0x00622023u, 0x00222824u, 0x00223025u,
        0x00223826u, 0x2428000Cu, 0x3449002Au, 0x00025080u
    };
    for (unsigned i = 0; i < sizeof(program)/sizeof(program[0]); ++i) {
        Translation t = translate_mips_to_arm(program[i]);
        printf("%02u MIPS %08lX: %s\n", i, (unsigned long)program[i], t.description.c_str());
        if (t.supported) printf("   ARM %08lX\n", (unsigned long)t.arm_word);
        else printf("   SKIP %s\n", t.error.c_str());
    }

    printf("\nPut your ROM at sdmc:/3d64/myrom.z64\n");
    printf("Press START to exit.\n");
    while (aptMainLoop()) {
        hidScanInput();
        if (hidKeysDown() & KEY_START) break;
        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }
    gfxExit();
    return 0;
}
