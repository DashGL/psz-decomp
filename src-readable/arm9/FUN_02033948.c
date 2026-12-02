// FUN_02033948 - readable. matched: src/arm9/FUN_02033948.c
/* Destructor for a stage ref-counted resource slot. */
#include <psz_stage_v2.h>

StageRefSlot *StageRefSlot_Dtor(StageRefSlot *slot)
{
    slot->vtable = g_StageRefSlotVtable;
    StageRefSlot_ClearList(slot);
    StageRefSlot_ReleaseData(slot);
    return slot;
}
