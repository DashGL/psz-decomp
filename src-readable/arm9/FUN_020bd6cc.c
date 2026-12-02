// FUN_020bd6cc - readable. matched: src/arm9/FUN_020bd6cc.c
/* Callback when DWC friend server sync succeeds: refresh friend states and enter ready state. */
#include <psz_engine_v4.h>

void DwcSession_OnFriendsUpdated(s32 status)
{
    DwcSession *active = g_DwcGlobals.session;

    if (active && !status) {
        DwcSession_SyncFriendOnline(active);
        active->state = DWC_STATE_READY;
    }
}
