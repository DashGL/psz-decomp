// FUN_020ae50c - readable. matched: src/arm9/FUN_020ae50c.c
/* Format a clamped non-negative integer into a UTF-16 digit buffer with optional leading padding characters. */
#include <psz_ui_v5.h>

s32 UiText_FormatDecimalU16(u16 *out_chars, u32 width_digits, s32 value, u16 pad_char)
{
    s32 power_ten = 1;
    u32 exp_idx = 0;

    for (; exp_idx < width_digits; exp_idx++)
        power_ten = UI_TEXT_RADIX_DEC * power_ten;
    if (out_chars) {
        s32 rem_val = value;
        s32 write_pos;
        u32 digit_idx, clear_idx;

        if (rem_val < 0)
            rem_val = 0;
        else if (rem_val >= power_ten)
            rem_val = power_ten - 1;
        write_pos = 0;
        for (digit_idx = 0; digit_idx < width_digits; digit_idx++) {
            s32 digit;
            power_ten /= UI_TEXT_RADIX_DEC;
            digit = rem_val / power_ten;
            rem_val -= digit * power_ten;
            if (UI_TO_U32(value) >= UI_TO_U32(power_ten)) {
                out_chars[write_pos] = UI_TO_U16(digit + UI_TEXT_ASCII_ZERO);
                write_pos++;
            } else if (pad_char) {
                out_chars[write_pos] = pad_char;
                write_pos++;
            }
        }
        for (clear_idx = write_pos; clear_idx < width_digits; clear_idx++)
            out_chars[clear_idx] = 0;
        return write_pos;
    }
    return UI_TEXT_ERR_NULL_BUF;
}
