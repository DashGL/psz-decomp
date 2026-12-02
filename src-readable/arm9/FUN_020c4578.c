// FUN_020c4578 - readable. matched: src/arm9/FUN_020c4578.c
/* Return 1 if both header bytes and all 7 entry halfwords of a TaskSlotRecord are zero. */
#include <psz_engine.h>

s32 TaskSlot_IsRecordEmpty(const TaskSlotRecord *rec)
{
    s32 idx;

    for (idx = 0; idx < TASK_REC_HEADER_BYTES; idx++)
        if (rec->header[idx])
            return 0;
    for (idx = 0; idx <= TASK_REC_BODY_LAST_IDX; idx++)
        if (rec->entries[idx])
            return 0;
    return 1;
}
