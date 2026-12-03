// FUN_02025fa0 - readable. matched: src/arm9/FUN_02025fa0.c
/* Return the socket's receive command pipe if present, otherwise its send command pipe. */
#include "psz_nns_arm_v3.h"

SoclCommandPipe *SOCLi_GetPrimaryPipe(SoclSocket3 *sock)
{
    SoclCommandPipe *pipe = sock->recv_pipe;

    if (!pipe)
        pipe = sock->send_pipe;
    return pipe;
}
