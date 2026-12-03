// FUN_020cc9c0 - readable. matched: src/arm9/FUN_020cc9c0.c
/* Release transient buddy status and auth fields on a profile during disconnect and prune if empty. */
#include "psz_upper_v7.h"

s32 Gpi_ResetProfileVisitor(GpiConnection **conn_ptr, GpiProfile *profile)
{
    GpiConnection *conn = *conn_ptr;
    if (profile->buddy_status && !conn->info_caching_buddy_only) {
        GsMem_Free(profile->buddy_status->status_str);
        profile->buddy_status->status_str = 0;
        GsMem_Free(profile->buddy_status->location_str);
        profile->buddy_status->location_str = 0;
        GsMem_Free(profile->buddy_status);
        profile->buddy_status = 0;
    }
    if (profile->buddy_status_info && !conn->info_caching_buddy_only) {
        GsMem_Free(profile->buddy_status_info->rich_status);
        profile->buddy_status_info->rich_status = 0;
        GsMem_Free(profile->buddy_status_info->game_type);
        profile->buddy_status_info->game_type = 0;
        GsMem_Free(profile->buddy_status_info->game_variant);
        profile->buddy_status_info->game_variant = 0;
        GsMem_Free(profile->buddy_status_info->game_mapname);
        profile->buddy_status_info->game_mapname = 0;
        if (profile->buddy_status_info->ext_keys) {
            GsArray_Free(profile->buddy_status_info->ext_keys);
            profile->buddy_status_info->ext_keys = 0;
        }
        GsMem_Free(profile->buddy_status_info);
        profile->buddy_status_info = 0;
    }
    GsMem_Free(profile->auth_sig);
    profile->auth_sig = 0;
    GsMem_Free(profile->peer_sig);
    profile->peer_sig = 0;
    profile->request_count = 0;
    if (!profile->cache || (conn->info_caching_buddy_only == 1 && !profile->buddy_status && !profile->buddy_status_info)) {
        Gpi_RemoveProfileNode(conn_ptr, profile);
        return 0;
    }
    return 1;
}
