// FUN_020bd800 - readable. matched: src/arm9/FUN_020bd800.c
/* Forward a DWC matchmaking completion callback to the active DwcSession instance. */
#include <psz_engine_v4.h>

void DwcSession_OnMatchCompleteThunk(
    s32 err, u32 cancel, u32 self_close, u32 host_close, u32 arg4, u32 arg5)
{
    DwcSession *active = g_DwcGlobals.session;

    if (active)
        DwcSession_OnMatchComplete(active, err, cancel, self_close, host_close, arg4, arg5);
}
