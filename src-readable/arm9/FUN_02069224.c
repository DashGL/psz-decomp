// FUN_02069224 - readable. matched: src/arm9/FUN_02069224.c
/* Convert an 8-digit packed BCD integer into binary, returning 0 if any nibble exceeds 9. */
#include <psz_nitro_arm_v2.h>

u32 RTCi_BcdToHex(u32 bcd)
{
    s32 nibble_idx;
    u32 decoded = 0;
    u32 place_val;

    for (nibble_idx = 0; nibble_idx < RTC_BCD_NIBBLE_COUNT; nibble_idx++) {
        if (((bcd >> (nibble_idx * 4)) & 15u) >= 10u)
            return 0;
    }
    place_val = 1u;
    for (nibble_idx = 0; nibble_idx < RTC_BCD_NIBBLE_COUNT; nibble_idx++) {
        decoded += place_val * ((bcd >> (nibble_idx * 4)) & 15u);
        place_val *= 10u;
    }
    return decoded;
}
