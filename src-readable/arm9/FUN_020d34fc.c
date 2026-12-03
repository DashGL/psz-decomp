// FUN_020d34fc - readable. matched: src/arm9/FUN_020d34fc.c
/* Accept an incoming GT2 connection with the caller's callback table. */
#include "psz_upper_v1.h"

s32 Gt2_Accept(void *conn, const void *callbacks)
{
    return Gti2_AcceptConnection(conn, callbacks);
}
