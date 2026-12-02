// FUN_020bd848 - readable. matched: src/arm9/FUN_020bd848.c
/* Initiate host matchmaking when the DWC session is ready and transition to host-matching. */
#include <psz_engine_v4.h>

s32 DwcSession_StartHostMatch(DwcSession *session)
{
    s32 started = 0;

    if (session->state == DWC_STATE_READY) {
        started = DWC_ConnectToAnybodyAsync(
            session->max_players, DwcSession_OnMatchCompleteThunk, 0, DwcSession_OnEvalPlayerNoOp, 0);
        if (started == 1)
            session->state = DWC_STATE_HOST_MATCHING;
    }
    return started;
}
