// FUN_020c7660 - readable. matched: src/arm9/FUN_020c7660.c
/* Toggle non-blocking mode on a DS socket via SOC_Fcntl and return 1 on success. */
#include "psz_upper_v2.h"

s32 GsSocket_SetBlocking(void *sock, s32 is_blocking)
{
    u32 sock_flags = Soc_Fcntl(sock, GS_SOCK_FCNTL_GETFL, 0);
    if (is_blocking)
        sock_flags &= ~GS_SOCK_O_NONBLOCK;
    else
        sock_flags |= GS_SOCK_O_NONBLOCK;
    return Soc_Fcntl(sock, GS_SOCK_FCNTL_SETFL, sock_flags) == 0;
}
