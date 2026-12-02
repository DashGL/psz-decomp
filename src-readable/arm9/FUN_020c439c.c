// FUN_020c439c - readable. matched: src/arm9/FUN_020c439c.c
/* Truncate a formatted decimal string to a fixed fractional precision and space-pad to width. */
#include <psz_engine_v5.h>

void TextFmt_PadDecimal(s8 *text_buf, u32 target_width, u32 frac_digits,
                        s32 align_side, u32 buf_capacity)
{
    s8 saved_text[TEXT_FMT_BUF_SIZE];
    s8 pad_buf[TEXT_FMT_BUF_SIZE];
    u32 cur_len;
    u32 scan_idx;

    if (!text_buf || !align_side)
        return;
    scan_idx = 0;
    ENG5_CLEAR_ARRAY(saved_text, TEXT_FMT_BUF_SIZE);
    ENG5_CLEAR_ARRAY(pad_buf, TEXT_FMT_BUF_SIZE);
    cur_len = PSZ_StrLenControl1(text_buf, TEXT_FMT_MAX_SCAN);
    for (; scan_idx < target_width - cur_len; scan_idx++)
        pad_buf[scan_idx] = ' ';
    PSZ_StrCopyPadControl1(saved_text, text_buf, cur_len);
    scan_idx = 0;
    while (saved_text[scan_idx] != '.')
        scan_idx++;
    saved_text[scan_idx + 1 + frac_digits] = 0;
    if (align_side == TEXT_ALIGN_LEFT) {
        PSZ_StrCopyPadControl1(text_buf, pad_buf, buf_capacity);
        PSZ_StrCatControl1(text_buf, saved_text, buf_capacity);
    } else if (align_side == TEXT_ALIGN_RIGHT) {
        PSZ_StrCopyPadControl1(text_buf, saved_text, buf_capacity);
        PSZ_StrCatControl1(text_buf, pad_buf, buf_capacity);
    }
}
