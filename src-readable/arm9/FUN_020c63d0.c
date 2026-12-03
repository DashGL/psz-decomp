// FUN_020c63d0 - readable. matched: src/arm9/FUN_020c63d0.c
/* Initialize a temporary 16-byte-key DS Protect RC4 context and decrypt a word-aligned buffer. */
#include "psz_arm9_final_d.h"

int FdDsProtect_DecryptBuffer(const void *key, const void *src, void *dst, u32 size)
{
    FdDsProtectRc4Ctx ctx;

    FdDsProtect_Rc4Init(&ctx, FD_AS_CU8_PTR(key), FD_DSPROTECT_KEY_LEN);
    return FdDsProtect_DecryptWords(&ctx, FD_AS_CU8_PTR(src), FD_AS_U8_PTR(dst), size) == FD_DSPROTECT_ERR_UNALIGNED ? FD_DSPROTECT_ERR_UNALIGNED : 0;
}
