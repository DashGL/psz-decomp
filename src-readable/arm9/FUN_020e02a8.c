// FUN_020e02a8 - readable. matched: src/arm9/FUN_020e02a8.c
/* Encode a byte buffer into DWC Base64 (or return required length if dst is null). */
#include "psz_upper_v6.h"

s32 DwcBase64_Encode(const char *src_buf, u32 src_len, char *dst_buf, u32 dst_len)
{
    u32 needed_len = (src_len / DWC_BASE64_IN_GROUP) * DWC_BASE64_OUT_GROUP
        + UPPER6_SELECT(src_len % DWC_BASE64_IN_GROUP, DWC_BASE64_OUT_GROUP, 0);
    if (dst_buf) {
        s32 chunk_len;
        const char *src_end;
        char *out_ptr;
        if (dst_len < needed_len)
            return -1;
        src_end = src_buf + src_len;
        out_ptr = dst_buf;
        for (; src_buf != src_end; out_ptr += DWC_BASE64_OUT_GROUP, src_buf += chunk_len) {
            u8 triplet[3];
            s32 rem_bits;
            s32 emit_chars;
            chunk_len = src_end - src_buf;
            rem_bits = UPPER6_TO_S32(UPPER6_TO_U32(chunk_len) * DWC_BASE64_BITS_PER_BYTE);
            emit_chars = (rem_bits / DWC_BASE64_BITS_PER_CHAR)
                + UPPER6_SELECT(rem_bits % DWC_BASE64_BITS_PER_CHAR, 1, 0);
            chunk_len = UPPER6_SELECT(chunk_len < 3, chunk_len, 3);
            MI_CpuFill8(triplet, 0, 3);
            MI_CpuCopy8(src_buf, triplet, chunk_len);
            out_ptr[0] = g_DwcBase64Alphabet[UPPER6_SHIFT_RIGHT_S32(triplet[0], 2)];
            out_ptr[1] = UPPER6_SELECT(
                emit_chars >= 2,
                g_DwcBase64Alphabet[((triplet[0] << 4) & DWC_BASE64_MASK_6BIT) | UPPER6_SHIFT_RIGHT_S32(triplet[1], 4)],
                DWC_BASE64_PAD_CHAR);
            out_ptr[2] = UPPER6_SELECT(
                emit_chars >= 3,
                g_DwcBase64Alphabet[((triplet[1] << 2) & DWC_BASE64_MASK_6BIT) | UPPER6_SHIFT_RIGHT_S32(triplet[2], 6)],
                DWC_BASE64_PAD_CHAR);
            out_ptr[3] = UPPER6_SELECT(
                emit_chars >= 4,
                g_DwcBase64Alphabet[triplet[2] & DWC_BASE64_MASK_6BIT],
                DWC_BASE64_PAD_CHAR);
        }
        return out_ptr - dst_buf;
    }
    return needed_len;
}
