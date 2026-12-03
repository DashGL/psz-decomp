// FUN_020caa9c - readable. matched: src/arm9/FUN_020caa9c.c
/* Encode local info cache pairs and send them to a peer profile as a type-0x69 buddy message. */
#include "psz_upper_v7.h"

s32 Gpi_SendPeerProfileInfo(GpiConnection **conn_ptr, GpiPeer *peer)
{
    const char *info_str;
    const char *owned_str;
    s32 send_err = Gpi_EncodeInfoCacheString(conn_ptr, &info_str);
    if (send_err)
        return send_err;
    if (!info_str)
        info_str = g_GpiEmptyBuddyMsg;
    send_err = Gpi_SendBuddyMessageInternal(conn_ptr, peer->profile_id, GP_BM_TYPE_INFO_SYNC, info_str, GP_BM_FLAGS_INFO_SYNC, 0);
    if (send_err)
        return send_err;
    owned_str = info_str;
    if (Upper7_StrCmp(owned_str, g_GpiEmptyBuddyMsg)) {
        GsMem_Free(owned_str);
        info_str = 0;
    }
    return GP_ERR_OK;
}
