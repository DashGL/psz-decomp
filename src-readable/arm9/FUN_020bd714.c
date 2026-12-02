// FUN_020bd714 - readable. matched: src/arm9/FUN_020bd714.c
/* Forward DWC match-completed callback arguments to the active WifiSession when present. */
#include <psz_engine_ext.h>

void WifiSession_OnMatchedCb(u32 err_code, u32 cancel_flag, u32 self_flag)
{
    WifiSessionExt *session = g_WifiSessionExt_D.session;

    if (session)
        WifiSession_HandleMatched(session, err_code, cancel_flag, self_flag);
}
