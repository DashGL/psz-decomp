// FUN_02033964 - readable. matched: src/arm9/FUN_02033964.c
/* Deleting destructor for a stage ref-counted resource slot. */
#include <psz_stage_v2.h>

StageRefSlot *StageRefSlot_Delete(StageRefSlot *slot)
{
    slot->vtable = g_StageRefSlotVtable;
    StageRefSlot_ClearList(slot);
    StageRefSlot_ReleaseData(slot);
    psz_delete(slot);
    return slot;
}
