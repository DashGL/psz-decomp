// FUN_020c4f70 - readable. matched: src/arm9/FUN_020c4f70.c
/* Apply the rolling XOR stream cipher over a save buffer using byte 0 as seed and cipher_key_step. */
#include <psz_engine_v3.h>

void SaveCardMgr_XorCryptBuffer(SaveCardManager *mgr, const u8 *src, u8 *dst, u32 byte_count)
{
    u8 key_byte = src[0];
    u32 byte_idx;

    if (src != dst)
        dst[0] = key_byte;
    for (byte_idx = 1; byte_idx < byte_count; byte_idx++) {
        dst[byte_idx] = src[byte_idx] ^ key_byte;
        key_byte = ENG3_KEY_STEP_ADD(key_byte, mgr->cipher_key_step);
    }
}
