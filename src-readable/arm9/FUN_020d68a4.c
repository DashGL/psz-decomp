// FUN_020d68a4 - readable. matched: src/arm9/FUN_020d68a4.c
/* Encode a byte sequence into GameSpy QR2 Base64 text in 3-to-4 byte groups. */
#include "psz_upper_v8.h"

void Qr2_EncodeBase64(const u8 *src, s32 len, char *dst)
{
    u8 group_in[4];
    u8 group_out[4];
    s32 offset = 0;
    while (offset < len) {
        s32 idx;
        for (idx = 0; idx <= 2; idx++, offset++) {
            if (offset < len)
                group_in[idx] = *src++;
            else
                group_in[idx] = 0;
        }
        group_out[0] = UPPER8_TO_S32(group_in[0]) >> 2;
        group_out[1] = ((group_in[0] & 3) << 4) + (UPPER8_TO_S32(group_in[1]) >> 4);
        group_out[2] = ((group_in[1] & 0xf) << 2) + (UPPER8_TO_S32(group_in[2]) >> 6);
        group_out[3] = group_in[2] & 0x3f;
        for (idx = 0; idx <= 3; idx++)
            *dst++ = Qr2_Base64Char(group_out[idx]);
    }
    *dst = 0;
}
