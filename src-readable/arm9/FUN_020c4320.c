// FUN_020c4320 - readable. matched: src/arm9/FUN_020c4320.c
/* Left- or right-pad a control-1 text string with a fill byte to reach the requested field width. */
#include <psz_engine_v5.h>

void TextFmt_PadToWidth(s8 *text_buf, s32 target_width, s32 align_side,
                        u32 buf_capacity, s8 fill_char)
{
    s8 saved_text[TEXT_FMT_BUF_SIZE];
    s8 pad_buf[TEXT_FMT_BUF_SIZE];
    u32 cur_len;
    s32 pad_idx;
    s32 pad_count;

    if (!text_buf || !align_side)
        return;
    pad_idx = 0;
    ENG5_CLEAR_ARRAY(saved_text, TEXT_FMT_BUF_SIZE);
    ENG5_CLEAR_ARRAY(pad_buf, TEXT_FMT_BUF_SIZE);
    cur_len = PSZ_StrLenControl1(text_buf, TEXT_FMT_MAX_SCAN);
    pad_count = ENG5_S32_SUB_U32(target_width, cur_len);
    for (; pad_idx < pad_count; ++pad_idx)
        pad_buf[pad_idx] = fill_char;
    PSZ_StrCopyPadControl1(saved_text, text_buf, cur_len);
    if (align_side == TEXT_ALIGN_LEFT) {
        PSZ_StrCopyPadControl1(text_buf, pad_buf, buf_capacity);
        PSZ_StrCatControl1(text_buf, saved_text, buf_capacity);
    } else if (align_side == TEXT_ALIGN_RIGHT)
        PSZ_StrCatControl1(text_buf, pad_buf, buf_capacity);
}
