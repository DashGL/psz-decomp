// FUN_020c36e4 - readable. matched: src/arm9/FUN_020c36e4.c
/* Convert half-width ASCII UTF-16LE characters to full-width equivalents, returning length + 1. */
#include <psz_engine.h>

u32 Str16_ToFullWidth(u16 *dst, const u16 *src, u32 capacity)
{
    u32 end_addr = ENGINE_STR16_END(dst, capacity);
    u32 count = 0;
    u16 ch;

    while (ENGINE_STR16_LT(dst, end_addr) && (ch = *src)) {
        switch (ch) {
        case STR16_ASCII_APOSTROPHE:
            ch = STR16_UNI_RSQUO;
            break;
        case STR16_ASCII_QUOTE:
            ch = STR16_UNI_RDQUO;
            break;
        default:
            if ((ch >= STR16_ASCII_PRINT_MIN && ch <= STR16_ASCII_PRINT_MAX) || ch == STR16_UNI_OVERLINE)
                ch = ENGINE_STR16_FULLWIDTH(ch);
            break;
        }
        *dst = ch;
        ++count;
        ++src;
        ++dst;
    }
    *dst = 0;
    return count + 1;
}
