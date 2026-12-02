// FUN_020bad50 - readable. matched: src/arm9/FUN_020bad50.c
/* Forward a packet send request to the active global local wireless session if present. */
#include <psz_engine_v4.h>

void WirelessSession_SendToGlobal(u32 target, void *buf, u32 size)
{
    void *active_session = g_WirelessSession;

    if (active_session)
        WirelessSession_SendPacket(active_session, target, buf, size);
}
