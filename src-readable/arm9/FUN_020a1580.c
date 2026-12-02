// FUN_020a1580 - readable. matched: src/arm9/FUN_020a1580.c
/* Test whether a title progress bit (0..99) is set in the packed flag byte array. */
#include <psz_hud_sys.h>

int TitleFlag_IsSet(u32 title_idx, const u8 *flag_bytes)
{
    int is_unlocked;

    if (title_idx < TITLE_FLAG_MAX_COUNT) {
        u8 byte_val = flag_bytes[title_idx >> 3];
        u8 bit_mask = Hud_BitU8(title_idx);
        is_unlocked = Hud_BoolEnum(byte_val & bit_mask);
    } else
        is_unlocked = 0;
    return is_unlocked;
}
