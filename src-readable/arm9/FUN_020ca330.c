// FUN_020ca330 - readable. matched: src/arm9/FUN_020ca330.c
/* Parse a GameSpy GP buddy status-info message, update or allocate the buddy record, and enqueue the status callback. */
#include "psz_arm9_final_d.h"

#define FD_GP_BSI_GET(key) do { \
    if (!FdGp_ValueForKey(message, (key), field_buf, 1024)) \
        FD_GP_FATAL(conn, 1, FdGp_ErrMalformedStatusDat); \
} while (0)
#define FD_GP_BSI_IP(key, member) do { \
    FD_GP_BSI_GET(key); \
    info->member = FD_HTONL(FdCrt_Atoi(field_buf)); \
} while (0)
#define FD_GP_BSI_STR(key, member) do { \
    FdGs_Free(info->member); \
    info->member = 0; \
    FD_GP_BSI_GET(key); \
    info->member = FdGs_StrDup(field_buf); \
} while (0)

int FdGp_ProcessBuddyStatusInfo(FdGpConn **conn, char *message)
{
    int profile_id;
    u32 timestamp;
    FdGpConn *state = *conn;
    FdGpProfile *profile;
    FdGpBuddyStatusInfo *info;
    FdGpBuddyStatusArg *resp = 0;
    char field_buf[1024];
    FdGpCallback cb;

    timestamp = FdGs_CurrentTimeMs(0);
    FD_GP_BSI_GET(FdGp_KeyProfileDat);
    profile_id = FdCrt_Atoi(field_buf);
    profile = FdGp_AddProfile(conn, profile_id);
    if (!profile)
        FD_GP_OOM(conn, FdGp_ErrOomStatusDat);

    info = profile->buddy_info;
    if (!info) {
        profile->buddy_info = FdGs_Malloc(sizeof(FdGpBuddyStatusInfo));
        if (!profile->buddy_info)
            FD_GP_OOM(conn, FdGp_ErrOomStatusDat);
        FdCrt_MemSet(profile->buddy_info, 0, sizeof(FdGpBuddyStatusInfo));
        if (profile->buddy_status) {
            profile->buddy_info->buddy_index = profile->buddy_status->buddy_index;
            FdGp_FreeLegacyStatus(profile->buddy_status);
            profile->buddy_status = 0;
        } else
            profile->buddy_info->buddy_index = state->num_buddies++;
        profile->buddy_info->extended_keys = FdGs_DArrayNew(8, 1, FdGp_FreeExtendedKey);
        info = profile->buddy_info;
        if (!info->extended_keys)
            FD_GP_OOM(conn, FdGp_ErrOomStatusDat);
    }

    FD_GP_BSI_GET(FdGp_KeyStateDat);
    info->status_state = FdCrt_Atoi(field_buf);
    FD_GP_BSI_IP(FdGp_KeyHostIpDat, host_ip);
    FD_GP_BSI_GET(FdGp_KeyHostPortDat);
    info->host_port = FD_AS_U16(FdCrt_Atoi(field_buf));
    FD_GP_BSI_IP(FdGp_KeyHostPrivIpDat, host_private_ip);
    FD_GP_BSI_IP(FdGp_KeyQueryIpDat, query_ip);
    FD_GP_BSI_GET(FdGp_KeyHostPrivPortDat);
    info->host_private_port = FD_AS_U16(FdCrt_Atoi(field_buf));
    FD_GP_BSI_GET(FdGp_KeyQueryPortDat);
    info->query_port = FD_AS_U16(FdCrt_Atoi(field_buf));
    FD_GP_BSI_GET(FdGp_KeyQuietFlagsDat);
    info->quiet_mode_flags = FdCrt_Atoi(field_buf);
    FD_GP_BSI_STR(FdGp_KeyRichStatusDat, rich_status);
    FD_GP_BSI_STR(FdGp_KeyGameTypeDat, game_type);
    FD_GP_BSI_STR(FdGp_KeyGameVariantDat, game_variant);
    FD_GP_BSI_STR(FdGp_KeyGameMapDat, game_map);
    FD_GP_BSI_GET(FdGp_KeySessionFlagsDat);
    info->session_flags = FdCrt_Atoi(field_buf);
    FD_GP_BSI_GET(FdGp_KeyProductIdDat);
    info->product_id = FdCrt_Atoi(field_buf);

    cb = state->cb_buddy_status;
    if (cb.func) {
        int status;
        resp = FdGs_Malloc(sizeof(FdGpBuddyStatusArg));
        if (!resp)
            FD_GP_OOM(conn, FdGp_ErrOomStatusDat);
        resp->timestamp = timestamp;
        resp->buddy_index = info->buddy_index;
        resp->profile_id = FD_AS_U32(profile_id);
        status = FdGp_AddCallback(conn, cb, resp, 0, 0);
        if (status)
            return status;
    }
    return FD_GP_OK;
}
