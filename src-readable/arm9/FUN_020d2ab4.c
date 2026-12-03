// FUN_020d2ab4 - readable. matched: src/arm9/FUN_020d2ab4.c
/* Return the remaining free byte capacity in a GT2 transfer buffer. */
#include "psz_upper_v1.h"

u32 Gti2_GetBufferFreeSpace(const Gti2Buffer *buf)
{
    return buf->size - buf->len;
}
