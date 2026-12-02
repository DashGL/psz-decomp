// FUN_020333b4 - readable. matched: src/arm9/FUN_020333b4.c
/* Clear all stage effect entries when clear_all is nonzero, or compact keeping only persistent entries. */
#include <psz_stage_col.h>

void StageEffectList_PruneOrClear(StageEffectList *effect_list, int clear_all)
{
    if (clear_all)
        effect_list->count = 0;
    else {
        int kept = 0;
        int entry_idx;
        int total = effect_list->count;
        for (entry_idx = 0; entry_idx < total; entry_idx++) {
            StageEffectEntry *cur = &effect_list->entries[entry_idx];
            int effect_type = cur->type;
            if (effect_type >= 0 && effect_type < STAGE_EFFECT_TYPE_MAX
                && (g_StageEffectMetaTable[effect_type].flags & STAGE_EFFECT_FLAG_PERSIST)) {
                StageEffectEntry_Copy(&effect_list->entries[kept], cur);
                ++kept;
            }
        }
        effect_list->count = kept;
    }
}
