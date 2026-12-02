// FUN_020bd6ec - readable. matched: src/arm9/FUN_020bd6ec.c
/* Forward a DWC friend-status notification callback to the active DwcSession instance. */
#include <psz_engine_v4.h>

void DwcSession_OnFriendStatusThunk(s32 index, u32 status, void *data, u32 len)
{
    DwcSession *active = g_DwcGlobals.session;

    if (active)
        DwcSession_OnFriendStatusChange(active, index, status, data, len);
}
