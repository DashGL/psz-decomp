// FUN_0206d248 - readable. matched: src/arm9/FUN_0206d248.c
/* Map a block index (0..11) to its room-code character via g_AreaBlockCharTable. */
#include <psz_field_ai.h>

extern const AreaBlockCharTable g_AreaBlockCharTable;

int AreaKey_GetBlockChar(s8 *out_char, s32 block_idx)
{
    if (block_idx >= 0 && block_idx < AREA_BLOCK_COUNT) {
        AreaBlockCharTable table = g_AreaBlockCharTable;

        *out_char = table.chars[block_idx];
        return 1;
    }
    return 0;
}
