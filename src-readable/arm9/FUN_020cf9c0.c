// FUN_020cf9c0 - readable. matched: src/arm9/FUN_020cf9c0.c
/* Free a GPI profile cache's string fields, extra array, and cache structure itself. */
#include "psz_upper_v2.h"

void Gpi_FreeProfileCache(GpiProfileCache *cache_rec)
{
    GsMem_Free(cache_rec->nick);
    cache_rec->nick = 0;
    GsMem_Free(cache_rec->uniquenick);
    cache_rec->uniquenick = 0;
    GsMem_Free(cache_rec->email);
    cache_rec->email = 0;
    GsMem_Free(cache_rec->first_name);
    cache_rec->first_name = 0;
    GsArray_Free(cache_rec->extra_array);
    cache_rec->extra_array = 0;
    GsMem_Free(cache_rec);
}
