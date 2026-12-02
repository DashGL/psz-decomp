// FUN_020bc658 - readable. matched: src/arm9/FUN_020bc658.c
/* Store the absolute value of a signed 32-bit fixed-point value into dst. */
#include <psz_engine_v4.h>

void Fx32_AbsToDst(u32 *dst, const u32 *src)
{
    u32 negated;
    s32 signed_val = *src;

    if (signed_val < 0) {
        negated = ENG4_ABS_NEG_U32(signed_val);
        src = &negated;
    }
    *dst = *src;
}
