// FUN_020e03ac - readable. matched: src/arm9/FUN_020e03ac.c
/* Decode a DWC Base64 string into dst (or return decoded byte length if dst is null). */
#include "psz_upper_v6.h"

s32 DwcBase64_Decode(const char *src_str, const u32 src_len, char *dst_buf, const u32 dst_len)
{
    s32 out_len;
    s32 idx;
    char sextets[4];
    if (src_len & 3)
        return -1;
    out_len = 0;
    for (idx = 0; UPPER6_TO_U32(idx) < src_len; idx++) {
        if (src_str[idx] != DWC_BASE64_PAD_CHAR)
            out_len += DWC_BASE64_BITS_PER_CHAR;
    }
    out_len /= DWC_BASE64_BITS_PER_BYTE_S32;
    if (dst_buf == 0)
        return out_len;
    if (dst_len < UPPER6_TO_U32(out_len))
        return -1;
    if (src_len == 0) {
        *dst_buf = '\0';
        return 0;
    }
    {
        char *out_ptr = dst_buf;
        do {
            for (idx = 0; idx < 4; idx++) {
                if (src_str[idx] >= 'A' && src_str[idx] <= 'Z')
                    sextets[idx] = UPPER6_TO_CHAR(src_str[idx] - 'A');
                else if (src_str[idx] >= 'a' && src_str[idx] <= 'z')
                    sextets[idx] = UPPER6_TO_CHAR(src_str[idx] - 'a' + 26);
                else if (src_str[idx] >= '0' && src_str[idx] <= '9')
                    sextets[idx] = UPPER6_TO_CHAR(src_str[idx] - '0' + 52);
                else if (src_str[idx] == '.')
                    sextets[idx] = DWC_BASE64_DOT_VAL;
                else if (src_str[idx] == '-')
                    sextets[idx] = DWC_BASE64_DASH_VAL;
                else
                    sextets[idx] = 0;
            }
            src_str += 4;
            out_ptr[0] = UPPER6_TO_CHAR((sextets[0] << 2) | (sextets[1] >> 4));
            if (out_ptr + 1 - dst_buf >= out_len)
                return UPPER6_PTR_DIFF(out_ptr + 1, dst_buf);
            out_ptr[1] = UPPER6_TO_CHAR((sextets[1] << 4) | (sextets[2] >> 2));
            if (out_ptr + 2 - dst_buf >= out_len)
                return UPPER6_PTR_DIFF(out_ptr + 2, dst_buf);
            out_ptr[2] = UPPER6_TO_CHAR((sextets[2] << 6) | sextets[3]);
            out_ptr += 3;
        } while (out_ptr - dst_buf < out_len);
        return UPPER6_PTR_DIFF(out_ptr, dst_buf);
    }
}
