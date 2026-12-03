// FUN_02002174 - readable. matched: src/arm9/FUN_02002174.c
/* Format an IEEE-754 double as a C99 hexadecimal floating-point string (%a / %A) right-aligned in buff. */
#pragma opt_dead_assignments off
#include "psz_arm9_final_a.h"

char *FaMsl_FloatToHexStr(double value, char *buf_end, FaPrintFormat fmt)
{
    char *out_ptr; unsigned char *raw_bytes; unsigned char nibble_ch;
    long raw_exp; FaPrintFormat exp_fmt; int hex_digits, bit_pos, idx;
    char *swap_ptr; FaDecForm dec_form; FaDecimal32 dec_val;
    double copy_val = value;

    if (fmt.precision > 509)
        return 0;

    dec_form.style = 0;
    dec_form.digits = 32;
    FaDec_NumToDec(&dec_form, copy_val, &dec_val);

    if (FaMath_Fabs(value) == 0.0) {
        out_ptr = buf_end - 6;
        FA_COPY_BYTES(out_ptr, g_FaHexZeroStr, 6);
        return out_ptr;
    }

    if (dec_val.sig.text[0] == 'I') {
        if (dec_val.sgn) {
            out_ptr = buf_end - 5;
            if (fmt.conversion_char == 'A')
                FA_COPY_BYTES(out_ptr, g_FaNegInfUpperStr, 5);
            else
                FA_COPY_BYTES(out_ptr, g_FaNegInfLowerStr, 5);
        } else {
            out_ptr = buf_end - 4;
            if (fmt.conversion_char == 'A')
                FA_COPY_BYTES(out_ptr, g_FaPosInfUpperStr, 4);
            else
                FA_COPY_BYTES(out_ptr, g_FaPosInfLowerStr, 4);
        }
        return out_ptr;
    } else if (dec_val.sig.text[0] == 'N') {
        if (dec_val.sgn) {
            out_ptr = buf_end - 5;
            if (fmt.conversion_char == 'A')
                FA_COPY_BYTES(out_ptr, g_FaNegNanUpperStr, 5);
            else
                FA_COPY_BYTES(out_ptr, g_FaNegNanLowerStr, 5);
        } else {
            out_ptr = buf_end - 4;
            if (fmt.conversion_char == 'A')
                FA_COPY_BYTES(out_ptr, g_FaPosNanUpperStr, 4);
            else
                FA_COPY_BYTES(out_ptr, g_FaPosNanLowerStr, 4);
        }
        return out_ptr;
    }

    exp_fmt.justification_options = 1;
    exp_fmt.sign_options = 1;
    exp_fmt.precision_specified = 0;
    exp_fmt.alternate_form = 0;
    exp_fmt.argument_options = 0;
    exp_fmt.field_width = 0;
    exp_fmt.precision = 1;
    exp_fmt.conversion_char = 'd';

    swap_ptr = FA_CHAR_PTR(&value);
    for (idx = 0; idx < 4; idx++) {
        char saved = swap_ptr[idx];
        swap_ptr[idx] = swap_ptr[7 - idx];
        swap_ptr[7 - idx] = saved;
    }

    raw_exp = (((FA_UINT(FA_UCHAR_PTR(&value)[1]) << 17) | (FA_UINT(FA_UCHAR_PTR(&value)[0]) << 25)) >> 21) & 0x7ff;
    out_ptr = FaMsl_LongToStr(FA_U32(raw_exp - 1023), buf_end, exp_fmt);
    if (fmt.conversion_char == 'a')
        *--out_ptr = 'p';
    else
        *--out_ptr = 'P';

    raw_bytes = FA_UCHAR_PTR(&value);
    for (hex_digits = fmt.precision, bit_pos = fmt.precision * 4 + 11;
         hex_digits >= 1;
         hex_digits--, bit_pos -= 4) {
        if (bit_pos < 64) {
            int bit_shift = 7 - (bit_pos & 7);
            nibble_ch = raw_bytes[bit_pos >> 3] >> bit_shift;
            if ((bit_pos & ~7) != ((bit_pos - 4) & ~7))
                nibble_ch |= (raw_bytes[(bit_pos >> 3) - 1] << 8) >> bit_shift;
            nibble_ch &= 0x0f;
            if (nibble_ch < 10)
                nibble_ch += '0';
            else if (fmt.conversion_char == 'a')
                nibble_ch += 'a' - 10;
            else
                nibble_ch += 'A' - 10;
        } else
            nibble_ch = '0';
        *--out_ptr = nibble_ch;
    }

    if (fmt.precision || fmt.alternate_form)
        *--out_ptr = '.';

    *--out_ptr = '1';
    if (fmt.conversion_char == 'a')
        *--out_ptr = 'x';
    else
        *--out_ptr = 'X';
    *--out_ptr = '0';

    if (dec_val.sgn)
        *--out_ptr = '-';
    else if (fmt.sign_options == 1)
        *--out_ptr = '+';
    else if (fmt.sign_options == 2)
        *--out_ptr = ' ';

    return out_ptr;
}
