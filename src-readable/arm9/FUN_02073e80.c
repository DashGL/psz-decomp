// FUN_02073e80 - readable. matched: src/arm9/FUN_02073e80.c
/* Destruct a Wi-Fi session by stopping and draining its driver before tearing down the base task. */
#include <psz_gameplay_v4.h>

NetWifiSession *NetWifiSession_Dtor(NetWifiSession *session)
{
    NetWifiDriver *drv;

    session->vtable = g_NetWifiSessionVtbl;
    drv = session->driver;
    if (drv) {
        drv->vtable[2](drv);
        while ((drv = session->driver)->is_busy)
            drv->vtable[3](drv);
        GP4_VTBL_DELETE_PTR(drv, session->driver);
    }
    Gp4_NetTaskBaseDtor(session);
    return session;
}
