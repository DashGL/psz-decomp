// FUN_020c7c48 - readable. matched: src/arm9/FUN_020c7c48.c
/* Send the GameSpy availability check datagram and record the send timestamp. */
#include "psz_upper_v2.h"

void GsAvail_SendCheckPacket(void)
{
    GsSocket_SendTo(g_GsAvailCheckState.socket, g_GsAvailCheckPacket, g_GsAvailCheckState.packet_len, 0, UPPER2_TO_PTR(g_GsAvailCheckAddr), GS_SOCK_ADDR_LEN);
    g_GsAvailCheckState.last_send_time = GsTime_GetCurrentMs();
}
