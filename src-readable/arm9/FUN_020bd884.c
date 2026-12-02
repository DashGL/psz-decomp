// FUN_020bd884 - readable. matched: src/arm9/FUN_020bd884.c
/* Start asynchronous DWC matchmaking and enable the match filter when the session is in state 6. */
#include <psz_engine_ext.h>

s32 WifiSession_StartMatching(WifiSessionExt *session)
{
    s32 started = 0;

    if (session->match_state == WIFI_MATCH_STATE_READY) {
        started = DWC_StartMatchAsync(WifiSession_OnMatchDoneCb, started);
        WifiSession_UpdateMatchFilter(session, 1);
    }
    return started;
}
