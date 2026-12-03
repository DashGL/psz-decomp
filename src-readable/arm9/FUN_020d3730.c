// FUN_020d3730 - readable. matched: src/arm9/FUN_020d3730.c
/* Return the parent GT2 socket handle associated with a connection. */
#include "psz_upper_v1.h"

s32 Gt2_GetConnectionSocket(Gt2Connection *conn)
{
    return conn->socket;
}
