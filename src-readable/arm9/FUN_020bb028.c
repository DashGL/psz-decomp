// FUN_020bb028 - readable. matched: src/arm9/FUN_020bb028.c
/* Transmit pkt through the wireless driver only when the session is in parent mode. */
#include <psz_engine_v2.h>

s32 WmSession_SendIfParent(WmSession *session, void *pkt)
{
    if (session->mode == WM_MODE_PARENT)
        return WmDriver_SendPacket(pkt);
    return 0;
}
