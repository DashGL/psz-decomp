// FUN_020c73ec - readable. matched: src/arm9/FUN_020c73ec.c
/* Format a 16-byte MD5 digest into a NUL-terminated 32-character lowercase hex string. */
#include "psz_upper_v2.h"

void GsMd5_FormatHex(const u8 *digest, char *hex_out)
{
    u32 byte_idx = 0;
    u32 out_pos = 0;
    do {
        hex_out[out_pos] = g_GsHexDigits[UPPER2_TO_S32(digest[byte_idx]) / 16];
        hex_out[out_pos + 1] = g_GsHexDigits[UPPER2_TO_S32(digest[byte_idx]) % 16];
        byte_idx++;
        out_pos += 2;
    } while (byte_idx < GS_MD5_DIGEST_LEN);
    hex_out[GS_MD5_HEX_LEN] = 0;
}
