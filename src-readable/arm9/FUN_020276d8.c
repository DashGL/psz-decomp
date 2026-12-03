// FUN_020276d8 - readable. matched: src/arm9/FUN_020276d8.c
/* Return 1 if a socket handle is valid-signed, removed from the active list, and not pending teardown. */
#include <psz_nns_arm_v2.h>

s32 SOCL_IsClosed(SoclSocket *sock)
{
    if (NNS2_SOCK_IS_VALID_HANDLE(sock) && SOCL_SocketIsInvalid(sock) && !SOCL_SocketIsInTrash(sock))
        return 1;
    return 0;
}
