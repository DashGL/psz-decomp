// FUN_02074cb8 - readable. matched: src/arm9/FUN_02074cb8.c
/* Poll local wireless guest events, entering ready state on title/lobby or stopping on cancel. */
#include <psz_gameplay_v4.h>

void NetLocalSession_PollGuest(NetLocalSession *session)
{
    s32 cur_state = GameStateManager_GetInstance()->curr_state;
    Gp4VtblObj *xport;

    if ((cur_state == GAME_STATE_TITLE_MENU || cur_state == GAME_STATE_LOBBY_MENU)
        && session->local_slot_id == NET_SLOT_NONE) {
        session->state = NET_LOCAL_STATE_READY;
        return;
    }
    if (Gp4_NetLocalPollEvent(session) == NET_POLL_CMD_STOP) {
        xport = session->transport;
        xport->vtable[2](xport);
        Gp4_NetOnSessionStopped();
        session->state = NET_LOCAL_STATE_IDLE;
    }
}
