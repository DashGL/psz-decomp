// FUN_020d686c - readable. matched: src/arm9/FUN_020d686c.c
/* Map a 6-bit index (0..63) to its Base64 ASCII character, or 0 if out of range. */
#include "psz_upper_v5.h"

u32 Qr2_EncodeBase64Char(u32 sextet)
{
    if (sextet < QR2_BASE64_UPPER_END)
        return UPPER5_TO_U8(sextet + 'A');
    if (sextet < QR2_BASE64_LOWER_END)
        return UPPER5_TO_U8(sextet + ('a' - QR2_BASE64_UPPER_END));
    if (sextet < QR2_BASE64_DIGIT_END)
        return UPPER5_TO_U8(sextet - (QR2_BASE64_LOWER_END - '0'));
    if (sextet == QR2_BASE64_PLUS_VAL)
        return '+';
    if (sextet == QR2_BASE64_SLASH_VAL)
        return '/';
    return 0;
}
