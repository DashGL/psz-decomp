// FUN_020c7af0 - readable. matched: src/arm9/FUN_020c7af0.c
/* Encode a byte buffer into a NUL-terminated GameSpy Base64 string using the selected alphabet. */
#include "psz_upper_v7.h"

void GsBase64_Encode(const s8 *src_buf, s8 *dst_buf, s32 src_len, s32 alphabet_mode)
{
    const s8 *sym_table;
    s32 rem_bytes = src_len;
    s8 *out_begin = dst_buf;
    s8 *pad_begin;
    s32 tail_mod;

    switch (alphabet_mode) {
    case 1:
        sym_table = g_Base64BracketSymTable;
        break;
    case 2:
        sym_table = g_Base64UrlSymTable;
        break;
    default:
        sym_table = g_Base64StdSymTable;
        break;
    }

    if (src_len > 0) {
        do {
            GsBase64_EncodeBlock(src_buf, UPPER7_TO_U8_PTR(dst_buf), UPPER7_SELECT(rem_bytes < 3, rem_bytes, 3));
            rem_bytes -= 3;
            dst_buf += 4;
            src_buf += 3;
        } while (rem_bytes > 0);
    }

    pad_begin = dst_buf;
    tail_mod = src_len % 3;
    if (tail_mod == 1)
        pad_begin = dst_buf - 2;
    else if (tail_mod == 2)
        pad_begin = dst_buf - 1;

    *dst_buf = 0;
    while (dst_buf > out_begin) {
        dst_buf--;
        if (dst_buf >= pad_begin)
            *dst_buf = sym_table[2];
        else {
            s8 sextet = *dst_buf;
            if (sextet <= GS_BASE64_UPPER_MAX)
                *dst_buf = UPPER7_TO_S8(sextet + 'A');
            else if (sextet <= GS_BASE64_LOWER_MAX)
                *dst_buf = UPPER7_TO_S8(sextet + ('a' - 26));
            else if (sextet <= GS_BASE64_DIGIT_MAX)
                *dst_buf = UPPER7_TO_S8(sextet - 4);
            else if (sextet == GS_BASE64_SYM0_VAL)
                *dst_buf = sym_table[0];
            else if (sextet == GS_BASE64_SYM1_VAL)
                *dst_buf = sym_table[1];
        }
    }
}
