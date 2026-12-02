// FUN_02073f10 - readable. matched: src/arm9/FUN_02073f10.c
/* Tick an active Wi-Fi session: run pre-tick, poll the driver vtable, and run post-tick. */
#include <psz_gameplay_v4.h>

void NetWifiSession_Tick(NetWifiSession *session)
{
    if (session->driver) {
        NetWifiDriver *drv;
        Gp4_NetWifiPreTick(session);
        drv = session->driver;
        drv->vtable[3](drv);
        Gp4_NetWifiPostTick();
    }
}
