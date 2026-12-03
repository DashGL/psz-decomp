// FUN_02027ed4 - readable. matched: src/arm9/FUN_02027ed4.c
/* Register a socket in the global active SOCL socket list. */
#include <psz_nns_arm_v2.h>

void SOCLi_SocketRegister(SoclSocket *sock)
{
    SOCLi_SocketRegisterToList(g_SoclActiveSocketList, sock);
}
