// FUN_020b8070 - readable. matched: src/arm9/FUN_020b8070.c
/* Return the door FX ID slice and count (2 or 3) for fx_type and cat_idx (0..2). */
#include <psz_engine_v2.h>

s32 StageDoorFx_GetEntryList(s32 **out_list, s32 *out_count, s32 fx_type, s32 cat_idx)
{
    if (cat_idx >= 0 && cat_idx < DOOR_FX_CATEGORY_COUNT) {
        if (!fx_type)
            *out_list = g_DoorFxPairs[cat_idx].ids;
        else
            *out_list = g_DoorFxTriples[cat_idx].ids;
        *out_count = fx_type == 0 ? DOOR_FX_PAIR_COUNT : DOOR_FX_TRIPLE_COUNT;
        return 1;
    }
    return 0;
}
