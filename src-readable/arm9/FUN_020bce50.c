// FUN_020bce50 - readable. matched: src/arm9/FUN_020bce50.c
/* Dispatch an outgoing packet through vtable slot 5 of the global NetSession. */
#include <psz_engine.h>

void NetSession_SendPacketFast(void *packet)
{
    NetSessionObj *session = g_NetSession_UNK;

    session->vtable->send_fast(session, packet);
}
