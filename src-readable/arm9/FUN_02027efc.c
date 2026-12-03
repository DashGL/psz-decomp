// FUN_02027efc - readable. matched: src/arm9/FUN_02027efc.c
/* Register a closed socket in the global SOCL teardown trash list. */
#include <psz_nns_arm_v2.h>

void SOCLi_SocketRegisterTrash(SoclSocket *sock)
{
    SOCLi_SocketRegisterToList(g_SoclTrashSocketList, sock);
}
