// FUN_020be37c - readable. matched: src/arm9/FUN_020be37c.c
/* Drop all remote peer slots except local_aid, clear match state, and return to ready state. */
#include <psz_engine_v4.h>

void DwcSession_DisconnectAllPeers(DwcSession *session)
{
    s32 aid;

    for (aid = 0; aid < NET_MAX_PEERS; aid++)
        if (aid != session->local_aid)
            DwcSession_DropPeer(session, aid);
    DWC_ClearMatchState();
    session->state = DWC_STATE_READY;
}
