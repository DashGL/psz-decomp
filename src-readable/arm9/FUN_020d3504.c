// FUN_020d3504 - readable. matched: src/arm9/FUN_020d3504.c
/* Reject an incoming GT2 connection with an optional reason payload. */
#include "psz_upper_v1.h"

void Gt2_Reject(void *conn, s32 reason, s32 reason_len)
{
    Gti2_RejectConnection(conn, reason, reason_len);
}
