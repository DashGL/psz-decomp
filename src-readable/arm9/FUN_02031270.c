// FUN_02031270 - readable. matched: src/arm9/FUN_02031270.c
/* Forward an indexed slot dispatch to the zone's slot controller if present. */
#include <psz_stage_v2.h>

void StageZoneCtrl_DispatchSlot(StageZoneCtrlV2 *zone, s32 index, void *arg_a, void *arg_b)
{
    void *ctrl = zone->slot_ctrl;
    if (ctrl)
        StageSlotCtrl_Dispatch(ctrl, index, arg_a, arg_b);
}
