// FUN_020ce110 - readable. matched: src/arm9/FUN_020ce110.c
/* Free and clear the GPI info-cache dynamic array owned by a connection. */
#include "psz_upper_v2.h"

void Gpi_ShutdownInfoCache(GpiConnection **conn_ptr)
{
    GpiConnection *conn = *conn_ptr;
    GsArray *cache_arr = conn->info_cache;
    if (cache_arr) {
        GsArray_Free(cache_arr);
        conn->info_cache = 0;
    }
}
