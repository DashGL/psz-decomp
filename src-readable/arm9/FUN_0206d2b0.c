// FUN_0206d2b0 - readable. matched: src/arm9/FUN_0206d2b0.c
/* Map a sub-area index (0..4) to its room-code character via g_AreaSubCharTable. */
#include <psz_field_ai.h>

extern const AreaSubCharTable g_AreaSubCharTable;

int AreaKey_GetSubChar(s8 *out_char, s32 sub_idx)
{
    if (sub_idx >= 0 && sub_idx < AREA_SUB_COUNT) {
        AreaSubCharTable table = g_AreaSubCharTable;

        *out_char = table.chars[sub_idx];
        return 1;
    }
    return 0;
}
