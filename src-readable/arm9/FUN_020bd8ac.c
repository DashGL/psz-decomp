// FUN_020bd8ac - readable. matched: src/arm9/FUN_020bd8ac.c
/* Initiate client matchmaking to a friend host and transition to client-matching on success. */
#include <psz_engine_v4.h>

s32 DwcSession_StartClientMatch(DwcSession *session, s32 server_idx)
{
    s32 started = 0;

    if (session->state == DWC_STATE_READY) {
        started = DWC_ConnectToGameServerAsync(
            server_idx, DwcSession_OnMatchCompleteThunk, 0, DwcSession_OnEvalPlayerNoOp, 0);
        if (started == 1)
            session->state = DWC_STATE_CLIENT_MATCHING;
    }
    return started;
}
