// FUN_020ce044 - readable. matched: src/arm9/FUN_020ce044.c
/* Free all duplicated string fields in a profile's info cache and clear the cache pointer. */
#include "psz_upper_v7.h"

void Gpi_FreeInfoCache(GpiProfile *profile)
{
    if (profile->cache) {
        GsMem_Free(profile->cache->nick);
        profile->cache->nick = 0;
        GsMem_Free(profile->cache->uniquenick);
        profile->cache->uniquenick = 0;
        GsMem_Free(profile->cache->email);
        profile->cache->email = 0;
        GsMem_Free(profile->cache->first_name);
        profile->cache->first_name = 0;
        GsMem_Free(profile->cache->last_name);
        profile->cache->last_name = 0;
        GsMem_Free(profile->cache->homepage);
        profile->cache->homepage = 0;
        GsMem_Free(profile->cache->aim_name);
        profile->cache->aim_name = 0;
        GsMem_Free(profile->cache);
        profile->cache = 0;
    }
}
