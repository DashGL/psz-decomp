// FUN_020c7bb8 - readable. matched: src/arm9/FUN_020c7bb8.c
/* Install custom allocate, release, resize, and memalign callbacks into GameSpy global state. */
#include "psz_upper_v2.h"

void GsMem_SetAllocators(void *(*alloc_fn)(u32), void (*free_fn)(void *), void *(*realloc_fn)(void *, u32), void *(*memalign_fn)(u32, u32))
{
    GsGlobalAllocState *state = &g_GsGlobalAlloc;
    state->allocate = alloc_fn;
    state->release = free_fn;
    state->resize = realloc_fn;
    state->memalign = memalign_fn;
}
