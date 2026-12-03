// FUN_020d3750 - readable. matched: src/arm9/FUN_020d3750.c
/* Store an application user-data word on a GT2 connection. */
#include "psz_upper_v1.h"

void Gt2_SetConnectionData(Gt2Connection *conn, s32 user_data)
{
    conn->user_data = user_data;
}
