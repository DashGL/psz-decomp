// FUN_02005350 - readable. matched: src/arm9/FUN_02005350.c
/* Scan an unsigned base-N integer literal from a reader callback, tracking sign, count, and overflow. */
#include "psz_arm9_final_a.h"

#define FA_UL_FETCH() (char_count++, (*read_proc)(read_arg, 0, 0))

unsigned long FaMsl_StrToUlong(int radix, int max_width, FaScanReadProc read_proc, void *read_arg, int *chars_scanned, int *is_negative, int *overflow)
{
    int scan_state = 1;
    int char_count = 0;
    int leading_spaces = 0;
    unsigned long accum = 0;
    unsigned long max_before_mul = 0;
    int ch;

    *is_negative = *overflow = 0;

    if (radix < 0 || radix == 1 || radix > 36 || max_width < 1)
        scan_state = 64;
    else
        ch = FA_UL_FETCH();

    if (radix)
        max_before_mul = 0xffffffffUL / FA_ULONG(radix);

    while (char_count <= max_width && ch != -1 && !(scan_state & 0x60)) {
        switch (scan_state) {
        case 1:
            if (FaCtype_IsSpace(ch)) {
                ch = (*read_proc)(read_arg, 0, 0);
                leading_spaces++;
                break;
            }
            if (ch == '+')
                ch = FA_UL_FETCH();
            else if (ch == '-') {
                ch = FA_UL_FETCH();
                *is_negative = 1;
            }
            scan_state = 2;
            break;
        case 2:
            if ((!radix || radix == 16) && ch == '0') {
                scan_state = 4;
                ch = FA_UL_FETCH();
            } else
                scan_state = 8;
            break;
        case 4:
            if (ch == 'X' || ch == 'x') {
                radix = 16;
                scan_state = 8;
                ch = FA_UL_FETCH();
            } else {
                if (!radix)
                    radix = 8;
                scan_state = 16;
            }
            break;
        case 8:
        case 16:
            if (!radix)
                radix = 10;
            if (!max_before_mul)
                max_before_mul = 0xffffffffUL / FA_ULONG(radix);
            if (FaCtype_IsDigit(ch)) {
                if ((ch -= '0') >= radix) {
                    if (scan_state == 16)
                        scan_state = 32;
                    else
                        scan_state = 64;
                    ch += '0';
                    break;
                }
            } else if (!FaCtype_IsAlpha(ch) || (FaCtype_ToUpper(ch) - 'A' + 10) >= radix) {
                if (scan_state == 16)
                    scan_state = 32;
                else
                    scan_state = 64;
                break;
            } else
                ch = FaCtype_ToUpper(ch) - 'A' + 10;
            scan_state = 16;
            if (accum > max_before_mul)
                *overflow = 1;
            accum *= FA_ULONG(radix);
            if (FA_ULONG(ch) > (0xffffffffUL - accum))
                *overflow = 1;
            accum += FA_ULONG(ch);
            ch = FA_UL_FETCH();
            break;
        }
    }

    if (!(scan_state & 0x34)) {
        char_count = 0;
        accum = 0;
        *chars_scanned = 0;
    } else
        *chars_scanned = char_count - 1 + leading_spaces;

    (*read_proc)(read_arg, ch, 1);
    return accum;
}
