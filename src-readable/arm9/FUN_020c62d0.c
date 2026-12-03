// FUN_020c62d0 - readable. matched: src/arm9/FUN_020c62d0.c
/* Transform a 4-byte-aligned ARM instruction buffer using DS Protect RC4 on low halfwords and XOR-1 on byte 2. */
#include "psz_arm9_final_d.h"

int FdDsProtect_CryptWords(FdDsProtectRc4Ctx *ctx, const u8 *src, u8 *dst, u32 size)
{
    u8 xor1_table[FD_RC4_SBOX_LEN];
    u32 offset;

    if (size & 3)
        return FD_DSPROTECT_ERR_UNALIGNED;
    FdDsProtect_BuildXor1Table(xor1_table);
    for (offset = 0; offset < size; offset += 4) {
        const u8 *in_word = src + offset;
        u8 *out_word = dst + offset;
        dst[offset] = src[offset] ^ FdDsProtect_Rc4NextByte(ctx);
        out_word[1] = in_word[1] ^ FdDsProtect_Rc4NextByte(ctx);
        out_word[2] = xor1_table[in_word[2]];
        out_word[3] = in_word[3];
    }
    return 0;
}
