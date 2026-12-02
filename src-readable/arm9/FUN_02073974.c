// FUN_02073974 - readable. matched: src/arm9/FUN_02073974.c
/* Read the active lobby slot indices and port from the global session when a lobby is active. */
#include <psz_gameplay_v3.h>

int NetSession_GetLobbyParams(s32 *out_slot_a, s32 *out_slot_b, u16 *out_port)
{
    if (Gp3_NetSessionHasLobby() == 1) {
        NetSessionGlobals *session = &g_NetSession;
        *out_slot_a = session->lobby_slot_a;
        *out_slot_b = session->lobby_slot_b;
        *out_port = session->lobby_port;
        return 1;
    }
    return 0;
}
