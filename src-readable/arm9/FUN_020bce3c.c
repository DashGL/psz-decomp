// FUN_020bce3c - readable. matched: src/arm9/FUN_020bce3c.c
/* Dispatch a packet through vtable slot 4 of the active global network session. */
#include <psz_engine_v4.h>

void NetSession_DispatchPacket(void *packet)
{
    NetSessionBase *active = g_NetSessionActive;

    active->vtbl->dispatch_packet(active, packet);
}
