// FUN_02091880 - readable. matched: src/arm9/FUN_02091880.c
/* Clear all 80 stage target entries and flags, reset half-capacity, and clear the global sentinel. */
#include <psz_ui_v4.h>

void StageTargetTable_ResetAll(StageTargetTable *table)
{
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < STAGE_TARGET_COUNT; slot_idx++) {
        StageTarget_ClearEntry(&table->entries[slot_idx]);
        table->flags[slot_idx] = 0;
    }
    table->capacity_half = STAGE_TARGET_HALF_CAP;
    StageTarget_ClearEntry(g_StageTargetSentinel);
}
