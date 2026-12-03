// FUN_020cfa00 - readable. matched: src/arm9/FUN_020cfa00.c
/* Return 1 when a GPI profile holds no active buddy, cache, auth, block, or request data. */
#include "psz_upper_v2.h"

s32 Gpi_CanFreeProfile(const GpiProfile *profile)
{
    return profile && !profile->auth_info && !profile->buddy_status && !profile->cache && !profile->request_count && !profile->block_sig;
}
