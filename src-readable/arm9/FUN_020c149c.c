// FUN_020c149c - readable. matched: src/arm9/FUN_020c149c.c
/* Allocate and construct a 24-byte range state helper initialized with low and high bounds. */
#include <psz_engine_v3.h>

void *RangeState_Create(u32 low, u32 high)
{
    void *created = psz_new(RANGE_STATE_ALLOC_SIZE);
    if (created)
        created = RangeState_Ctor(created, low, high);
    return created;
}
