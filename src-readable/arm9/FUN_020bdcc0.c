// FUN_020bdcc0 - readable. matched: src/arm9/FUN_020bdcc0.c
/* Leave an active or pending DWC match, close all peer connections, and return to ready state. */
#include <psz_engine_v4.h>

s32 DwcSession_LeaveMatch(DwcSession *session)
{
    s32 cur_state = session->state;
    s32 aid;

    if (cur_state == DWC_STATE_HOST_MATCHING ||
        cur_state == DWC_STATE_CLIENT_MATCHING ||
        cur_state == DWC_STATE_IN_MATCH) {
        DwcSession_SetMatchFlag(session, 0);
        DWC_CloseAllConnectionsHard();
        for (aid = 0; aid < NET_MAX_PEERS; aid++)
            DwcSession_ClosePeerQueue(session, aid);
        DWC_ClearMatchState();
        session->local_aid = NET_AID_NONE;
        session->state = DWC_STATE_READY;
        return 1;
    }
    return 0;
}
