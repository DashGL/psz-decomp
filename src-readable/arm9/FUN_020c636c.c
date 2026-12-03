// FUN_020c636c - readable. matched: src/arm9/FUN_020c636c.c
/* Forward DS Protect word-buffer decryption to the symmetric stream transform routine. */
#include "psz_arm9_final_d.h"

int FdDsProtect_DecryptWords(FdDsProtectRc4Ctx *ctx, const u8 *src, u8 *dst, u32 size)
{
    return FdDsProtect_CryptWords(ctx, src, dst, size);
}
