// FUN_02048330 - readable. matched: src/arm9/FUN_02048330.c
/* Invoke virtual slot 1 (deleting destructor) on an aura FX slot set through a triple null guard. */
#include <psz_stage_v4.h>

void AuraFxSlotSet_VirtualDelete(StageV4VtableObj *slot_set)
{
    STAGE_V4_TRIPLE_GUARD_VT(slot_set, 1);
}
