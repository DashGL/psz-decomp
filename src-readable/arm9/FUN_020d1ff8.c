// FUN_020d1ff8 - readable. matched: src/arm9/FUN_020d1ff8.c
/* Return non-zero if the GameSpy stats backend socket is currently open. */
#include "psz_upper_v3.h"

s32 Gstats_IsConnected(void)
{
    return g_GstatsConnState[2] != GSTATS_SOCKET_INVALID;
}
