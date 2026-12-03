// FUN_020ce0dc - readable. matched: src/arm9/FUN_020ce0dc.c
/* Allocate the GPI info-cache dynamic array on a connection, setting an OOM error on failure. */
#include "psz_upper_v2.h"

s32 Gpi_InitInfoCache(GpiConnection **conn_ptr)
{
    GpiConnection *conn = *conn_ptr;
    conn->info_cache = GsArray_New(GP_INFO_CACHE_ELEM_SIZE, GP_INFO_CACHE_INIT_CAP, Gpi_FreeInfoCachePair);
    if (!conn->info_cache) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrOutOfMemory);
        return GP_ERR_MEMORY;
    }
    return GP_ERR_OK;
}
