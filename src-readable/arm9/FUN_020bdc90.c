// FUN_020bdc90 - readable. matched: src/arm9/FUN_020bdc90.c
/* Cancel active DWC matchmaking when the WifiSession is in an in-progress match state. */
#include <psz_engine.h>

s32 WifiSession_CancelMatch(WifiSession *session)
{
    switch (session->state) {
    case WIFI_STATE_MATCH_5:
    case WIFI_STATE_MATCH_6:
    case WIFI_STATE_MATCH_8:
    case WIFI_STATE_MATCH_9:
        DWC_CancelMatching();
        return 1;
    default:
        return 0;
    }
}
