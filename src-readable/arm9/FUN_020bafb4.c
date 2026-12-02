// FUN_020bafb4 - readable. matched: src/arm9/FUN_020bafb4.c
/* Return the local wireless AID when the transport state matches the active WM role, else -1. */
#include <psz_engine_ext.h>

s32 WirelessTransport_GetActiveAid(WirelessTransport *transport)
{
    switch (transport->state) {
    case WM_TRANSPORT_IDLE:
        break;
    case WM_TRANSPORT_PARENT:
        if (Wireless_GetMode() == WM_MODE_PARENT)
            return Wireless_GetLocalAid();
        break;
    case WM_TRANSPORT_CHILD:
        if (Wireless_GetMode() == WM_MODE_CHILD)
            return Wireless_GetLocalAid();
        break;
    }
    return WM_AID_INVALID;
}
