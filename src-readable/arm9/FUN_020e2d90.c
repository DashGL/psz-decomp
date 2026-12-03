// FUN_020e2d90 - readable. matched: src/arm9/FUN_020e2d90.c
/* Invoke the friend update completion callback and advance friend state to 2. */
#include "psz_upper_v4.h"

void DwcFriend_InvokeUpdateCallback(void)
{
    DwcFriendWork *work = g_DwcFriendGlobals.ctrl;
    work->update_cb(0, work->update_result, work->update_param);
    g_DwcFriendGlobals.ctrl->state = DWC_FRIEND_STATE_COMPLETE;
}
