// FUN_02073ec4 - readable. matched: src/arm9/FUN_02073ec4.c
/* Deleting destructor for a Wi-Fi session: stop/drain/delete driver, base task, and task memory. */
#include <psz_gameplay_v4.h>

NetWifiSession *NetWifiSession_Delete(NetWifiSession *session)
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
    Gp4_FreeTaskMem(session);
    return session;
}
