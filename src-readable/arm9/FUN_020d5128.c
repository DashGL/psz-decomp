// FUN_020d5128 - readable. matched: src/arm9/FUN_020d5128.c
/* Mark a GT2 socket as closing, close its connections, and free it immediately if none remain. */
#include "psz_upper_v3.h"

void Gti2_CloseSocketInternal(Gti2Socket *sock)
{
    if (!sock->close_flag) {
        sock->close_flag = 1;
        Gt2_CloseAllConnections(sock);
        if (Gti2_IsSocketEmpty(sock))
            Gti2_FreeSocketInternal(sock);
    }
}
