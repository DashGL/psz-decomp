// FUN_020a1a54 - readable. matched: src/arm9/FUN_020a1a54.c
/* Latch the portal switch active bit once, notify the stage event manager, and arm trigger B. */
#include <psz_ui_v2.h>

void StagePortalSwitch_Activate(StagePortalSwitch *portal_sw)
{
    if (!(portal_sw->state_flags & STAGE_PORTAL_ACTIVATED_BIT)) {
        portal_sw->state_flags |= STAGE_PORTAL_ACTIVATED_BIT;
        StageEventMgr_NotifyFlag(g_StageEventMgrPtr, STAGE_PORTAL_EVENT_ID,
                                 UiV2_BoolToInt(portal_sw->notify_mode));
        StageChildTrigger_Arm(&portal_sw->trigger_b, 1, 0);
    }
}
