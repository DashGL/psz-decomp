// FUN_020b27ec - readable. matched: src/arm9/FUN_020b27ec.c
/* Roll 1 or 2 outgoing branch links for a map room node against its chance threshold and update counters. */
#include <psz_ui_v6.h>

s32 MapGenCtrl_RollBranchCount(MapGenCtrl *ctrl, MapGenItemNode *room_item, s32 dir_idx, u32 max_branches)
{
    s32 chance_thresh;
    s32 branch_amt;
    u32 roll_val;

    if (!max_branches)
        return 0;
    {
        u32 use_alt = (room_item->flags & MAPGEN_ROOM_FLAG_BRANCH_ALT) != 0;
        if (use_alt)
            chance_thresh = ctrl->settings->alt_branch_chance;
        else
            chance_thresh = ctrl->settings->std_branch_chance;
    }
    roll_val = UiV6_MapGenRandBounded(MAPGEN_BRANCH_ROLL_MAX);
    if (max_branches >= 2u && roll_val < UIV6_TO_U32(chance_thresh))
        branch_amt = 2;
    else
        branch_amt = 1;
    UiV6_MapGenSetLinkType(room_item, dir_idx, branch_amt);
    room_item->link_count++;
    ctrl->branch_used++;
    UiV6_MapGenNotifyBranch(ctrl, room_item, branch_amt, 0);
    return branch_amt;
}
