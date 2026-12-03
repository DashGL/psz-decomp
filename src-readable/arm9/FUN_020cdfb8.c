// FUN_020cdfb8 - readable. matched: src/arm9/FUN_020cdfb8.c
/* Deep-copy a profile's info cache record and its owned strings when GP info caching is enabled. */
#include "psz_upper_v7.h"

s32 Gpi_SetInfoCache(GpiConnection **conn_ptr, GpiProfile *profile, const GpiInfoCacheRaw *src_cache)
{
    if (!(*conn_ptr)->info_caching)
        return 1;
    Gpi_FreeInfoCache(profile);
    profile->cache = GsMem_Alloc(sizeof(GpiInfoCacheRaw));
    if (profile->cache) {
        *(GpiInfoCacheRaw *)profile->cache = *src_cache;
        profile->cache->nick = GsStr_Dup(UPPER7_TO_VOIDPTR(src_cache->words[0]));
        profile->cache->uniquenick = GsStr_Dup(UPPER7_TO_VOIDPTR(src_cache->words[1]));
        profile->cache->email = GsStr_Dup(UPPER7_TO_VOIDPTR(src_cache->words[2]));
        profile->cache->first_name = GsStr_Dup(UPPER7_TO_VOIDPTR(src_cache->words[3]));
        profile->cache->last_name = GsStr_Dup(UPPER7_TO_VOIDPTR(src_cache->words[4]));
        profile->cache->homepage = GsStr_Dup(UPPER7_TO_VOIDPTR(src_cache->words[5]));
        profile->cache->aim_name = GsStr_Dup(UPPER7_TO_VOIDPTR(src_cache->words[50]));
    }
    if (profile->cache)
        return 1;
    return 0;
}
