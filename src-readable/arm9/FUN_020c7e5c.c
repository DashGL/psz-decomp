// FUN_020c7e5c - readable. matched: src/arm9/FUN_020c7e5c.c
/* Release the dynamic task array owned by a GameSpy Core context. */
#include "psz_upper_v1.h"

void GsCore_FreeTaskArray(GsCoreContext *ctx)
{
    GsArray_Free(ctx->task_array);
}
