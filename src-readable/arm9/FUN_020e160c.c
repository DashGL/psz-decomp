// FUN_020e160c - readable. matched: src/arm9/FUN_020e160c.c
/* Return the peer AID stored in a GT2 connection's DWC metadata. */
#include "psz_upper_v4.h"

u32 DwcConn_GetAidFromConn(void *conn)
{
    return Upper4_Gt2_GetConnInfo(conn)->aid;
}
