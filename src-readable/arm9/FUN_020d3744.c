// FUN_020d3744 - readable. matched: src/arm9/FUN_020d3744.c
/* Return the remaining free byte space in a GT2 connection's incoming buffer. */
#include "psz_upper_v1.h"

u32 Gt2_GetIncomingBufferFreeSpace(const Gt2Connection *conn)
{
    return conn->in_buf_size - conn->in_buf_len;
}
