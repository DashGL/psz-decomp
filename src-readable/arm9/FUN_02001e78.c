// FUN_02001e78 - readable. matched: src/arm9/FUN_02001e78.c
/* Format a 64-bit integer backwards into buff_end according to MSL printf format flags, base, and precision. */
#include "psz_arm_tail_v1.h"

char *MSL_LongLongToStr(s64 num, char *buff_end, At1MslPrintFormat fmt)
{
    u64 base;
    u64 mag;
    int is_neg = 0;
    int digits = 0;
    s8 *cursor = AT1_PTR(buff_end);

    *--cursor = 0;
    if (!num && !fmt.precision && !(fmt.alternate && fmt.conversion == 'o'))
        return AT1_CHAR_PTR(cursor);

    switch (fmt.conversion) {
    case 'd':
    case 'i':
        base = 10;
        if (num < 0) {
            if (num != MSL_INT64_MIN_RAW)
                num = -num;
            is_neg = 1;
        }
        break;
    case 'o':
        base = 8;
        fmt.sign = 0;
        break;
    case 'u':
        base = 10;
        fmt.sign = 0;
        break;
    case 'x':
    case 'X':
        base = 16;
        fmt.sign = 0;
        break;
    }

    mag = AT1_U64(num);
    do {
        int digit = AT1_INT(mag % base);
        mag /= base;
        *--cursor = AT1_S8((digit < 10) ? (digit + '0') : ((fmt.conversion == 'x') ? (digit + 'a' - 10) : (digit + 'A' - 10)));
        digits++;
    } while (mag);

    if (base == 8 && fmt.alternate && *cursor != '0') {
        *--cursor = '0';
        digits++;
    }

    if (fmt.padding == 2) {
        fmt.precision = fmt.width;
        if (is_neg || fmt.sign)
            fmt.precision--;
        if (base == 16 && fmt.alternate)
            fmt.precision -= 2;
    }

    if (AT1_INT(AT1_U32(fmt.precision) + AT1_U32(buff_end - AT1_CHAR_PTR(cursor))) > MSL_FORMAT_BUF_MAX)
        return 0;

    while (digits < fmt.precision) {
        *--cursor = '0';
        digits++;
    }

    if (base == 16 && fmt.alternate) {
        *--cursor = AT1_S8(fmt.conversion);
        *--cursor = '0';
    }

    if (is_neg)
        *--cursor = '-';
    else if (fmt.sign == 1)
        *--cursor = '+';
    else if (fmt.sign == 2)
        *--cursor = ' ';

    return AT1_CHAR_PTR(cursor);
}
