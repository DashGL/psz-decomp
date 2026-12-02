// FUN_02033488 - readable. matched: src/arm9/FUN_02033488.c
/* Return 1 if the stage effect list contains an entry matching effect_type, else 0. */
#include <psz_stage_col.h>

int StageEffectList_ContainsType(StageEffectList *effect_list, u32 effect_type)
{
    int entry_idx;
    for (entry_idx = 0; entry_idx < effect_list->count; entry_idx++)
        if (effect_list->entries[entry_idx].type == effect_type)
            return 1;
    return 0;
}
