// FUN_020e2be0 - readable. matched: src/arm9/FUN_020e2be0.c
/* Reset the DWC friend state, buddy state, and update flag if initialized. */
#include "psz_upper_v4.h"

void DwcFriend_ClearState(void)
{
    if (g_DwcFriendGlobals.ctrl) {
        g_DwcFriendGlobals.ctrl->state = 0;
        g_DwcFriendGlobals.ctrl->buddy_state = 0;
        g_DwcFriendGlobals.ctrl->update_flag = 0;
    }
}
