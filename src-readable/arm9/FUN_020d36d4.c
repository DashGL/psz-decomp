// FUN_020d36d4 - readable. matched: src/arm9/FUN_020d36d4.c
/* Immediately close a GT2 connection without waiting for a graceful handshake. */
#include "psz_upper_v1.h"

void Gt2_CloseConnectionHard(void *conn)
{
    Gti2_CloseConnection(conn, 1);
}
