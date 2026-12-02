// FUN_0206d27c - readable. matched: src/arm9/FUN_0206d27c.c
/* Map a variant index (0..6) to its room-code character via g_AreaVariantCharTable. */
#include <psz_field_ai.h>

extern const AreaVariantCharTable g_AreaVariantCharTable;

int AreaKey_GetVariantChar(s8 *out_char, s32 variant_idx)
{
    if (variant_idx >= 0 && variant_idx < AREA_VARIANT_COUNT) {
        AreaVariantCharTable table = g_AreaVariantCharTable;

        *out_char = table.chars[variant_idx];
        return 1;
    }
    return 0;
}
