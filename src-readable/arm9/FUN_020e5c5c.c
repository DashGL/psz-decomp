// FUN_020e5c5c - readable. matched: src/arm9/FUN_020e5c5c.c
/* Extract the Nth slash-delimited token from a match buddy command string. */
#include "psz_upper_v6.h"

s32 DwcMatch_ExtractSlashToken(char *dst_buf, const char *src_str, s32 token_index)
{
    const char *str_end = Upper6_StrChr(src_str, 0);
    s32 step = 0;
    for (; step < token_index; step++) {
        char *slash = Upper6_StrChr(src_str, DWC_MATCH_SLASH_DELIM);
        if (slash == 0)
            return -1;
        src_str = slash + 1;
    }
    {
        const char *tok_end = Upper6_StrChr(src_str, DWC_MATCH_SLASH_DELIM);
        s32 tok_len;
        if (tok_end == 0)
            tok_end = str_end;
        if (src_str == tok_end)
            return -1;
        tok_len = tok_end - src_str;
        MI_CpuCopy8(src_str, dst_buf, tok_len);
        dst_buf[tok_len] = 0;
        return tok_len;
    }
}
