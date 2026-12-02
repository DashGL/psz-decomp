// FUN_020bb9a4 - readable. matched: src/arm9/FUN_020bb9a4.c
/* Handle WM port send completion: mark send slot ready, notify status, and fire user callback. */
#include <psz_engine_ext.h>

void Wireless_OnPortSendComplete(WirelessPortDesc *port_desc)
{
    WirelessPortCallback user_cb;

    g_WirelessMgrExt_DAT.send_ready = 1;
    if (port_desc->port_status == 0)
        Wireless_NotifySendDone(1);
    else
        Wireless_NotifySendDone(0);
    user_cb = g_WirelessMgrExt_DAT.port_cb;
    if (user_cb)
        user_cb(port_desc);
}
