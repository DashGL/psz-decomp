// FUN_0202d720 - readable. matched: src/arm9/FUN_0202d720.c
/* Encode a little-endian 16-bit-limb big integer into a big-endian byte buffer. */
#include <psz_nns_arm_v2.h>

void CPSi_BigIntToBEBytes(u8 *dst_bytes, const u16 *src_limbs, s32 byte_len)
{
    dst_bytes += byte_len - 1;
    while (byte_len > 1) {
        *dst_bytes-- = NNS2_U8(*src_limbs);
        *dst_bytes-- = NNS2_U8(*src_limbs++ >> 8);
        byte_len -= 2;
    }
    if (byte_len > 0)
        *dst_bytes = NNS2_U8(*src_limbs);
}
