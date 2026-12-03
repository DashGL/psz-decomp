// FUN_02001c2c - readable. matched: src/arm9/FUN_02001c2c.c
/* Format a 32-bit integer into a scratch buffer backwards in octal, decimal, or hex for printf (long2str). */
#include "psz_sdk_arm_v4.h"

char *MSL_LongToStr(u32 num, char *buf_end, MslV4PrintFormat fmt)
{
    u32 radix;
    s32 digit;
    char *cursor = buf_end;
    s32 is_neg = 0, out_len = 0, prec = fmt.precision;
    s32 conv = fmt.conversion;
    u32 sign_mode = fmt.sign;

    *--cursor = 0;
    if (!num && !prec && (!fmt.alternate || conv != 'o'))
        return cursor;
    switch (conv) {
    case 'd':
    case 'i':
        radix = 10;
        if (SDK_V4_S32(num) < 0) {
            if (num != MSL_V4_INT_MIN_U32)
                num = 0u - num;
            is_neg = 1;
        }
        break;
    case 'u':
        radix = 10;
        sign_mode = 0;
        break;
    case 'o':
        radix = 8;
        sign_mode = 0;
        break;
    case 'x':
    case 'X':
        radix = 16;
        sign_mode = 0;
        break;
    }
    do {
        digit = num % radix;
        num /= radix;
        if (digit < 10)
            digit += '0';
        else if (conv == 'x')
            digit += 'a' - 10;
        else
            digit += 'A' - 10;
        *--cursor = (char)digit;
        out_len++;
    } while (num);
    if (radix == 8 && fmt.alternate && *cursor != '0') {
        *--cursor = '0';
        out_len++;
    }
    if (fmt.padding == MSL_V4_PAD_ZERO) {
        prec = fmt.width;
        if (is_neg || sign_mode)
            --prec;
        if (radix == 16 && fmt.alternate)
            prec -= 2;
    }
    if (SDK_V4_S32(SDK_V4_U32(prec) + SDK_V4_U32(buf_end - cursor)) > MSL_V4_LONG2STR_MAX_LEN)
        return 0;
    while (out_len < prec) {
        *--cursor = '0';
        out_len++;
    }
    if (radix == 16 && fmt.alternate) {
        *--cursor = (char)conv;
        *--cursor = '0';
    }
    if (is_neg)
        *--cursor = '-';
    else if (sign_mode == 1)
        *--cursor = '+';
    else if (sign_mode == 2)
        *--cursor = ' ';
    return cursor;
}
