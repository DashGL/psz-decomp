// FUN_020bd198 - readable. matched: src/arm9/FUN_020bd198.c
/* Release buffers and queues for all 4 peer slots in a WifiSession. */
#include <psz_engine.h>

void WifiSession_ReleaseAllPeers(WifiSession *session)
{
    s32 slot;

    for (slot = 0; slot < WIFI_PEER_MAX; slot++)
        WifiSession_ReleasePeerSlot(session, slot);
}
