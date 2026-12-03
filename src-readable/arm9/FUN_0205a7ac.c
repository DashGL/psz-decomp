// FUN_0205a7ac - readable. matched: src/arm9/FUN_0205a7ac.c
/* Compute HMAC-SHA1 over a loaded overlay image using the global key and compare against expected. */
#include "psz_nitro_arm_v5.h"

s32 FSi_CompareOverlayDigest(const u8 *expected, const void *data, u32 size)
{
    u8 calc_digest[MATH_SHA1_DIGEST_SIZE];
    u8 key_buf[MATH_SHA1_BLOCK_SIZE];
    u32 byte_off;
    MI_CpuFill8(calc_digest, 0, MATH_SHA1_DIGEST_SIZE);
    MI_CpuCopy8(g_FsOverlayDigestKey.key_ptr, key_buf, g_FsOverlayDigestKey.key_len);
    MATH_CalcHMACSHA1(calc_digest, data, size, key_buf, g_FsOverlayDigestKey.key_len);
    for (byte_off = 0; byte_off < MATH_SHA1_DIGEST_SIZE; byte_off += 4) {
        if (N5_FS_U32_AT(calc_digest, byte_off) != N5_FS_U32_AT(expected, byte_off))
            break;
    }
    return byte_off == MATH_SHA1_DIGEST_SIZE;
}
