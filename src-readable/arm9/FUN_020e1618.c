// FUN_020e1618 - readable. matched: src/arm9/FUN_020e1618.c
/* Return the slot index stored in a GT2 connection's DWC metadata. */
#include "psz_upper_v4.h"

u32 DwcConn_GetIndexFromConn(void *conn)
{
    return Upper4_Gt2_GetConnInfo(conn)->index;
}
