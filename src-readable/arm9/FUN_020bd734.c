// FUN_020bd734 - readable. matched: src/arm9/FUN_020bd734.c
/* Forward DWC peer-closed callback slot index to clear that peer slot in the active WifiSession. */
#include <psz_engine_ext.h>

void WifiSession_OnPeerClosedCb(u32 err_code, u32 is_server, u32 is_self, s32 peer_slot)
{
    WifiSessionExt *session = g_WifiSessionExt_D.session;

    if (session)
        WifiSession_ClearPeerSlot(session, peer_slot);
}
