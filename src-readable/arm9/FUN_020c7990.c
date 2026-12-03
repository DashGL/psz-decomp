// FUN_020c7990 - readable. matched: src/arm9/FUN_020c7990.c
/* Decode a GameSpy Base64 string using the selected variant alphabet table and write the decoded byte length. */
#include "psz_game_v10.h"

void GsBase64_Decode(const char *src, char *dst, int src_len, int *out_len, int variant)
{
    char quad[4];
    int idx = 0;
    int out_pos = 0;
    const char *alpha_tbl;

    switch (variant) {
    case 1:
        alpha_tbl = G10_Base64TblVariant1;
        break;
    case 2:
        alpha_tbl = G10_Base64TblVariant2;
        break;
    default:
        alpha_tbl = G10_Base64TblDefault;
        break;
    }
    if (src_len <= 0) {
        if (out_len)
            *out_len = 0;
        *dst = 0;
        return;
    }
    for (; idx < src_len && src[idx] != alpha_tbl[2]; idx++) {
        char ch = src[idx];
        if (ch >= '0' && ch <= '9')
            quad[idx % 4] = ch + 4;
        else if (ch >= 'a' && ch <= 'z')
            quad[idx % 4] = ch - 0x47;
        else if (ch >= 'A' && ch <= 'Z')
            quad[idx % 4] = ch - 0x41;
        else if (alpha_tbl[0] == ch)
            quad[idx % 4] = 0x3e;
        else if (alpha_tbl[1] == ch)
            quad[idx % 4] = 0x3f;
        else {
            if (src[idx] == alpha_tbl[2] || !src[idx])
                break;
            if (out_len)
                *out_len = 0;
            *dst = 0;
            return;
        }
        if (idx % 4 == 3) {
            G10_Base64DecodeBlock(quad, dst + out_pos, 4);
            out_pos += 3;
        }
    }
    if (idx) {
        idx %= 4;
        if (idx) {
            G10_MemSet(quad + idx, alpha_tbl[2], 4 - idx);
            G10_Base64DecodeBlock(quad, dst + out_pos, idx);
            if (idx == 3)
                out_pos += 2;
            else
                out_pos += 1;
        }
    }
    if (out_len)
        *out_len = out_pos;
}
