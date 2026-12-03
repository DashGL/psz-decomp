// FUN_02055c78 - readable. matched: src/arm9/FUN_02055c78.c
/* Decode a DS cartridge backup device descriptor into EEPROM, FLASH, or FRAM geometry and timing parameters. */
#include "psz_arm9_final_b.h"

void CARD_IdentifyBackupCore(int descriptor)
{
    u32 *info = g_FbCardCommonPtr;
    u32 byte_size;
    int mem_type, variant;

    FbMi_CpuFill8(FB_U8_PTR(info) + 24, 0, 72);
    info[1] = FB_U32(descriptor);
    info[22] = 0x203f;
    if (!descriptor)
        return;

    byte_size = 1u << ((descriptor >> 8) & 255);
    mem_type = descriptor & 255;
    variant = (descriptor >> 16) & 255;
    info[6] = byte_size;
    FB_U8_AT(info, 84) = 255;

    if (mem_type == 1) {
        do {
            switch (byte_size) {
            case 512:
                info[9] = 16;
                info[10] = 1;
                info[11] = 5;
                FB_U8_AT(info, 84) = 240;
                break;
            case 8192:
                info[9] = 32;
                info[10] = 2;
                info[11] = 5;
                FB_U8_AT(info, 84) = 0;
                break;
            case 65536:
                info[9] = 128;
                info[10] = 2;
                info[11] = 10;
                FB_U8_AT(info, 84) = 0;
                break;
            default:
                continue;
            }
            info[7] = info[9];
            info[22] |= 0x40;
            info[22] |= 0x4300;
            return;
        } while (0);
    } else if (mem_type == 2) {
        do {
            switch (byte_size) {
            case 0x40000:
            case 0x80000:
            case 0x100000:
                info[12] = 25;
                info[13] = 300;
                info[20] = 300;
                info[16] = 5000;
                info[22] |= 0x480;
                break;
            case 0x200000:
                info[12] = 23;
                info[13] = 300;
                info[16] = 500;
                info[17] = 5000;
                info[14] = 10000;
                info[15] = 60000;
                FB_U8_AT(info, 84) = 0;
                info[22] |= 0x80;
                info[22] |= 0x5400;
                break;
            case 0x400000:
                info[16] = 600;
                info[17] = 3000;
                info[18] = 70;
                info[19] = 150;
                info[14] = 23000;
                info[15] = 800000;
                FB_U8_AT(info, 84) = 0;
                info[8] = 4096;
                info[22] |= 0x1000;
                info[22] |= 0x4000;
                info[22] |= 0x8000;
                break;
            case 0x800000:
                if (!variant) {
                    info[16] = 1000;
                    info[17] = 3000;
                    info[14] = 68000;
                    info[15] = 160000;
                    FB_U8_AT(info, 84) = 0;
                    info[22] |= 0x1000;
                    info[22] |= 0x4000;
                } else if (variant == 1) {
                    info[16] = 1000;
                    info[17] = 3000;
                    info[14] = 68000;
                    info[15] = 160000;
                    FB_U8_AT(info, 84) = 132;
                    info[22] |= 0x1000;
                    info[22] |= 0x4000;
                }
                break;
            default:
                continue;
            }
            info[7] = 65536;
            info[9] = 256;
            info[10] = 3;
            info[11] = 5;
            info[22] |= 0xb40;
            return;
        } while (0);
    } else if (mem_type == 3 && (byte_size == 8192 || byte_size == 32768)) {
        info[9] = byte_size;
        info[7] = byte_size;
        info[10] = 2;
        FB_U8_AT(info, 84) = 0;
        info[22] |= 0x40;
        info[22] |= 0x4300;
        return;
    }

    info[6] = info[1] = 0;
    g_FbCardCommonPtr[0] = 3;
}
