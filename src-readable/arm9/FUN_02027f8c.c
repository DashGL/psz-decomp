// FUN_02027f8c - readable. matched: src/arm9/FUN_02027f8c.c
/* Return 1 if a socket handle is non-positive or absent from the active SOCL socket list. */
#include <psz_nns_arm_v2.h>

s32 SOCL_SocketIsInvalid(SoclSocket *sock)
{
    if (NNS2_SOC_IS_NONPOS_HANDLE(sock) || !SOCLi_SocketFindInList(g_SoclActiveSocketList, sock))
        return 1;
    return 0;
}
