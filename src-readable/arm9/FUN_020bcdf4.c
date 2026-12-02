// FUN_020bcdf4 - readable. matched: src/arm9/FUN_020bcdf4.c
/* Clear the active global NetSession pointer while returning the receiver pointer. */
#include <psz_engine.h>

void *NetSession_ClearGlobal(void *session)
{
    g_NetSession_DAT = 0;
    return session;
}
