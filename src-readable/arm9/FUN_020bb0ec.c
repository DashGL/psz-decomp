// FUN_020bb0ec - readable. matched: src/arm9/FUN_020bb0ec.c
/* Select a scanned wireless parent by index and initiate a child connection. */
#include <psz_engine.h>

s32 Wireless_ConnectToParent(s32 parent_idx)
{
    if (Wireless_GetParentInfo(parent_idx) && g_WirelessSelectedParent == WIRELESS_PARENT_NONE) {
        g_WirelessSelectedParent = parent_idx;
        if (!Wireless_StartConnect()) {
            g_WirelessMgr_DAT.target_mode = WIRELESS_REQ_DISCONNECT;
            Wireless_StepStateMachine();
        }
        return 1;
    }
    return 0;
}
