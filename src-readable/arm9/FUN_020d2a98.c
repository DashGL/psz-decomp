// FUN_020d2a98 - readable. matched: src/arm9/FUN_020d2a98.c
/* Allocate backing memory of the requested byte capacity for a GT2 transfer buffer. */
#include "psz_upper_v3.h"

s32 Gti2_AllocateBuffer(Gti2BufferU *buf, u32 capacity)
{
    buf->data = GsMem_Alloc(capacity);
    if (!buf->data)
        return 0;
    buf->size = capacity;
    return 1;
}
