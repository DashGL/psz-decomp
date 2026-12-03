// FUN_02027f14 - readable. matched: src/arm9/FUN_02027f14.c
/* Unregister a socket from the global active SOCL socket list. */
#include <psz_nns_arm_v2.h>

void SOCLi_SocketUnregister(SoclSocket *sock)
{
    SOCLi_SocketUnregisterFromList(g_SoclActiveSocketList, sock);
}
