// FUN_02027fc0 - readable. matched: src/arm9/FUN_02027fc0.c
/* Return 1 if a socket is currently queued in the closed-socket trash list. */
#include <psz_nns_arm_v2.h>

s32 SOCL_SocketIsInTrash(SoclSocket *sock)
{
    return SOCLi_SocketFindInList(g_SoclTrashSocketList, sock) != 0;
}
