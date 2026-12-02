// FUN_020bce64 - readable. matched: src/arm9/FUN_020bce64.c
/* Tick the active global NetSession via vtable slot 3 if present. */
#include <psz_engine.h>

void NetSession_Poll(void)
{
    NetSessionObj *session = g_NetSession_DAT;

    if (session)
        session->vtable->poll(session);
}
