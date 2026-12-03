// FUN_020271f8 - readable. matched: src/arm9/FUN_020271f8.c
/* Return the number of free bytes available in a socket's circular send buffer. */
#include <psz_nns_arm_v2.h>

s32 SOCLi_GetSendBufferFreeSpace(SoclSocket *sock)
{
    SoclSendPipe *pipe = sock->send_pipe;
    s32 capacity = pipe->ring_size;
    s32 write_pos = pipe->write_idx;
    s32 read_pos = pipe->read_idx;
    s32 free_bytes = read_pos - write_pos - 1;

    if (free_bytes < 0)
        free_bytes += capacity;
    return free_bytes;
}
