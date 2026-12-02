// FUN_020bd7e0 - readable. matched: src/arm9/FUN_020bd7e0.c
/* Forward DWC connection event callback arguments to the active WifiSession when present. */
#include <psz_engine_ext.h>

void WifiSession_OnConnectionCb(u32 event_a, u32 event_b, u32 event_c)
{
    WifiSessionExt *session = g_WifiSessionExt_G.session;

    if (session)
        WifiSession_HandleConnection(session, event_a, event_b, event_c);
}
