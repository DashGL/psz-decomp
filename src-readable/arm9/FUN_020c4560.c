// FUN_020c4560 - readable. matched: src/arm9/FUN_020c4560.c
/* Clear a 16-byte TaskSlotRecord in two MI_CpuFill8 passes (2-byte header, 14-byte entries). */
#include <psz_engine.h>

void TaskSlot_ClearRecord(TaskSlotRecord *rec)
{
    MI_CpuFill8(rec->header, 0, TASK_REC_HEADER_BYTES);
    MI_CpuFill8(rec->entries, 0, TASK_REC_BODY_BYTES);
}
