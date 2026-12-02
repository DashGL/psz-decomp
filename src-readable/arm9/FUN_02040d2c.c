// FUN_02040d2c - readable. matched: src/arm9/FUN_02040d2c.c
/* Return 1 if the indexed stage event track slot has no bound event descriptor. */
#include <psz_stage_ext.h>

s32 StageEvent_IsTrackEmpty(StageEventCtrl *ctrl, u32 slot_idx)
{
    return ctrl->tracks[slot_idx].kind_desc == 0;
}
