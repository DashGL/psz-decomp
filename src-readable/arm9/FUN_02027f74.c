// FUN_02027f74 - readable. matched: src/arm9/FUN_02027f74.c
/* Unregister a socket from the global SOCL teardown trash list. */
#include <psz_nns_arm_v2.h>

void SOCLi_SocketUnregisterTrash(SoclSocket *sock)
{
    SOCLi_SocketUnregisterFromList(g_SoclTrashSocketList, sock);
}
