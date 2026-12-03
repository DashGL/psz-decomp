// FUN_020cf558 - readable. matched: src/arm9/FUN_020cf558.c
/* Free all dynamically allocated status, extended status, info cache, and signature fields on a profile. */
#include "psz_upper_v7.h"

void Gpi_FreeProfile(GpiProfile *profile)
{
    if (profile->buddy_status) {
        GsMem_Free(profile->buddy_status->status_str);
        profile->buddy_status->status_str = 0;
        GsMem_Free(profile->buddy_status->location_str);
        profile->buddy_status->location_str = 0;
        GsMem_Free(profile->buddy_status);
        profile->buddy_status = 0;
    }
    if (profile->buddy_status_info) {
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
    Gpi_FreeInfoCache(profile);
    GsMem_Free(profile->auth_sig);
    profile->auth_sig = 0;
    GsMem_Free(profile->peer_sig);
    profile->peer_sig = 0;
}
