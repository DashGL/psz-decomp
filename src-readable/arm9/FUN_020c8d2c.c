// FUN_020c8d2c - readable. matched: src/arm9/FUN_020c8d2c.c
/* Populate a caller's buddy status output record from the GameSpy GP buddy table by index. */
#include "psz_game_v10.h"

int GpBuddy_GetStatus(G10GpConn *conn, int buddy_idx, G10GpBuddyStatusOut *out_status)
{
    G10GpConnInner *inner;
    G10GpProfileNode *node;

    if (!conn || !conn->inner)
        return G10_GP_ERR_BAD_PARAM;
    inner = conn->inner;
    if (inner->simulation) {
        G10_MemSet(out_status, 0, G10_GP_STATUS_STRUCT_SIZE);
        return G10_GP_RESULT_OK;
    }
    if (!out_status) {
        G10_GpSetErrorString(conn, G10_GpErrInvalidStatusPtr);
        return G10_GP_ERR_BAD_PARAM;
    }
    {
        int buddy_count = inner->buddy_count;
        if (buddy_idx < 0 || buddy_idx >= buddy_count) {
            G10_GpSetErrorString(conn, G10_GpErrInvalidBuddyIdx);
            return G10_GP_ERR_BAD_PARAM;
        }
    }
    node = G10_GpGetProfileByIndex(conn, buddy_idx);
    if (!node) {
        G10_GpSetErrorString(conn, G10_GpErrInvalidBuddyIdx);
        return G10_GP_ERR_BAD_PARAM;
    }
    if (node->info && !node->info->status_code) {
        out_status->profile_id = node->profile_id;
        out_status->status_code = node->info->status_code;
        out_status->status_str[0] = 0;
        out_status->location_str[0] = 0;
        out_status->ip = node->info->ip;
        out_status->port = node->info->port;
        out_status->quiet_flags = node->info->quiet_flags;
    } else {
        if (!node->status)
            G10_AssertFail(G10_GpAssertBuddyStatus, G10_GpAssertMsgBuddy, G10_GpAssertFileBuddy, 0x64f);
        out_status->profile_id = node->profile_id;
        out_status->status_code = node->status->status_code;
        if (node->status->status_str)
            G10_GpCopyStrSafe(out_status->status_str, node->status->status_str, G10_GP_STATUS_STR_SIZE);
        else
            out_status->status_str[0] = 0;
        if (node->status->location_str)
            G10_GpCopyStrSafe(out_status->location_str, node->status->location_str, G10_GP_STATUS_STR_SIZE);
        else
            out_status->location_str[0] = 0;
        out_status->ip = node->status->ip;
        out_status->port = node->status->port;
        out_status->quiet_flags = node->status->quiet_flags;
    }
    return G10_GP_RESULT_OK;
}
