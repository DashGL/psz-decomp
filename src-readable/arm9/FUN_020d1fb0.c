// FUN_020d1fb0 - readable. matched: src/arm9/FUN_020d1fb0.c
/* Shut down the active GStats socket, close games, and free the game list. */
#include "psz_upper_v5.h"

void Gstats_CloseConnection(void)
{
    if (g_GstatsSocketState.sock != GSTATS_SOCK_INVALID) {
        GsSocket_Shutdown(g_GstatsSocketState.sock, GSTATS_SHUTDOWN_BOTH);
        GsSocket_Close(g_GstatsSocketState.sock);
    }
    g_GstatsSocketState.sock = GSTATS_SOCK_INVALID;
    Gstats_CloseGameInternal();
    if (g_GstatsState.game_list) {
        GsMem_Free(g_GstatsState.game_list);
        g_GstatsState.game_list = 0;
        g_GstatsState.connected = 0;
        g_GstatsState.init_state = 0;
    }
}
