// FUN_020ce0c0 - readable. matched: src/arm9/FUN_020ce0c0.c
/* Free and clear both key and value strings of a GPI info-cache pair entry. */
#include "psz_upper_v2.h"

void Gpi_FreeInfoCachePair(void *pair_ptr)
{
    GpiInfoCachePair *pair = pair_ptr;
    GsMem_Free(pair->key);
    pair->key = 0;
    GsMem_Free(pair->value);
    pair->value = 0;
}
