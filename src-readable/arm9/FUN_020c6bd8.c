// FUN_020c6bd8 - readable. matched: src/arm9/FUN_020c6bd8.c
/* Return the GameSpy context pointer if its ready flag is set, otherwise NULL. */
#include "psz_upper_v1.h"

GsAvailableCtx *GsCommon_CheckInitialized(GsAvailableCtx *ctx)
{
    if (!ctx->ready)
        return 0;
    return ctx;
}
