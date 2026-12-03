// FUN_0202d6c4 - readable. matched: src/arm9/FUN_0202d6c4.c
/* Decode a big-endian byte buffer into a zero-padded little-endian 16-bit-limb big integer. */
#include <psz_nns_arm_v2.h>

void CPSi_BigIntFromBEBytes(u16 *dst_limbs, const u8 *src_bytes, s32 byte_len, u32 limb_count)
{
    MI_CpuFill8(dst_limbs, 0, limb_count * 2);
    src_bytes += NNS2_U32(byte_len) - 1;
    while (byte_len > 1) {
        u32 lo_byte = src_bytes[0];
        u32 hi_byte = src_bytes[-1];
        *dst_limbs++ = NNS2_U16(lo_byte + (hi_byte << 8));
        byte_len -= 2;
        src_bytes -= 2;
    }
    if (byte_len > 0)
        *dst_limbs = src_bytes[0];
}
