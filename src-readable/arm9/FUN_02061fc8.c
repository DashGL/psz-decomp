// FUN_02061fc8 - readable. matched: src/arm9/FUN_02061fc8.c
/* Compute the 16-bit one's-complement checksum over a halfword-aligned Multiboot buffer. */
#include "psz_nitro_arm_v3.h"

u16 MBi_CalcChecksum16(const u16 *data_ptr, s32 byte_len)
{
    u32 acc = 0;
    s32 halfwords = byte_len >> 1;

    while (halfwords > 0) {
        acc += *data_ptr++;
        halfwords--;
    }
    acc = (acc >> 16) + N3_U16(acc);
    acc += acc >> 16;
    return N3_U16(acc ^ 0xffff);
}
