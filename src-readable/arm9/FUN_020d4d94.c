// FUN_020d4d94 - readable. matched: src/arm9/FUN_020d4d94.c
/* Allocate a 160-byte GT2 connection record via the GameSpy allocator. */
#include "psz_upper_v1.h"

void *Gti2_AllocConnection(void)
{
    return GsMem_Alloc(GTI2_CONN_ALLOC_SIZE);
}
