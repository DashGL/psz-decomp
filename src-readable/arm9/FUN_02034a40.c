// FUN_02034a40 - readable. matched: src/arm9/FUN_02034a40.c
/* Dispatch each type-0 bind command in a stage object's two-byte command sequence. */
#include <psz_stage_v4.h>

void StageObj_DispatchBindCmds(void *stage_obj, const StageObjBindSeqV4 *seq)
{
    const StageObjBindEntryV4 *entry = seq->entries;
    u32 total = seq->count;
    u32 idx;
    for (idx = 0; idx < total; idx++, entry++) {
        u32 kind = entry->cmd_type;
        if (kind < STAGE_OBJ_BIND_TYPE_MAX) {
            StageV4SlotBindFn handler = g_StageObjBindTableV4[kind];
            if (handler)
                handler(stage_obj, entry->arg);
        }
    }
}
