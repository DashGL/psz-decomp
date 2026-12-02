// FUN_020bd244 - readable. matched: src/arm9/FUN_020bd244.c
/* Advance the DWC Wi-Fi session state machine, decrement cooldown timer, and poll errors. */
#include <psz_engine_v5.h>

void DwcSession_Update(DwcSession *session)
{
    switch (session->state) {
    case DWC_STATE_IDLE:
        break;
    case DWC_STATE_STARTING:
        DwcSession_StartLogin(session);
        break;
    case DWC_STATE_LOGIN:
    case DWC_STATE_LOGIN_WAIT:
        DwcLib_ProcessFriendsMatch();
        break;
    case DWC_STATE_READY:
        DwcSession_PollReady(session);
        DwcLib_ProcessFriendsMatch();
        break;
    case DWC_STATE_POLL_A:
    case DWC_STATE_POLL_B:
        DwcLib_ProcessFriendsMatch();
        break;
    case DWC_STATE_MATCH_A:
    case DWC_STATE_MATCH_B:
    case DWC_STATE_MATCH_C:
    case DWC_STATE_IN_MATCH:
        DwcSession_PollMatching(session);
        break;
    case DWC_STATE_SHUTDOWN:
        if (DwcLib_CloseConnectionsAsync(session))
            DwcSession_FinishShutdown(session);
        break;
    }
    if (session->cooldown_timer)
        session->cooldown_timer--;
    DwcSession_PollError(session);
}
