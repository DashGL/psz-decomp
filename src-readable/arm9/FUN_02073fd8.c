// FUN_02073fd8 - readable. matched: src/arm9/FUN_02073fd8.c
/* Query the Wi-Fi session's local peer ID, returning 0 in standalone state or -1 if absent. */
#include <psz_gameplay_v4.h>

s32 NetWifiSession_GetLocalPeerId(NetWifiSession *session)
{
    if (session->conn_state == NET_WIFI_STATE_STANDALONE)
        return 0;
    if (session->driver) {
        Gp4QueryVtblObj *drv_query = GP4_AS_VOID_PTR(session->driver);
        return drv_query->vtable[6](drv_query);
    }
    return NET_SLOT_NONE;
}
