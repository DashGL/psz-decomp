// FUN_0209794c - readable. matched: src/arm9/FUN_0209794c.c
/* Record the selected slot on the action controller and notify its linked AI manager. */
#include <psz_net_ext.h>

void NpcActionCtrl_SelectSlot(NpcActionCtrl *ctrl, s32 slot_val)
{
    ctrl->selected_slot = slot_val;
    NpcAiMgr_NotifySelection(ctrl->ai_mgr, ctrl->category_id, ctrl->selected_slot);
}
