// FUN_020d3740 - readable. matched: src/arm9/FUN_020d3740.c
/* Return the total incoming message buffer size of a GT2 connection. */
#include "psz_upper_v1.h"

s32 Gt2_GetIncomingBufferSize(Gt2Connection *conn)
{
    return conn->in_buf_size;
}
