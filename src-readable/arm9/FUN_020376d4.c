// FUN_020376d4 - readable. matched: src/arm9/FUN_020376d4.c
/* Resolve a stage drop class and slot index into (out_type, out_id) from the standard or extra tables. */
#include <psz_stage_col.h>

void StageActor_ResolveDropEntry(void *actor_ctx, s32 drop_class, s32 slot_idx, s32 *out_type, s32 *out_id)
{
    *out_type = -1;
    *out_id = -1;
    if (slot_idx >= 0 && slot_idx <= STAGE_DROP_STD_MAX) {
        if (drop_class >= 0 && drop_class < STAGE_DROP_CLASS_COUNT) {
            *out_type = (slot_idx == STAGE_DROP_STD_MAX) ? STAGE_DROP_TYPE_RARE : STAGE_DROP_TYPE_STD;
            *out_id = g_StageDropStdTable[drop_class][slot_idx];
        }
    } else if (slot_idx >= STAGE_DROP_EXTRA_MIN && slot_idx <= STAGE_DROP_EXTRA_MAX) {
        *out_type = (slot_idx == STAGE_DROP_EXTRA_MAX) ? STAGE_DROP_TYPE_SPECIAL : STAGE_DROP_TYPE_RARE;
        *out_id = g_StageDropExtraTable[slot_idx - STAGE_DROP_EXTRA_MIN];
    }
}
