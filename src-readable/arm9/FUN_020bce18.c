// FUN_020bce18 - readable. matched: src/arm9/FUN_020bce18.c
/* Non-deleting destructor for NetSession: clear the global pointer and return receiver. */
#include <psz_engine.h>

void *NetSession_Dtor(void *session)
{
    g_NetSession_DAT = 0;
    return session;
}
