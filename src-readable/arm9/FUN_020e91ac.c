// FUN_020e91ac - readable. matched: src/arm9/FUN_020e91ac.c
/* Dispatch a DWC matchmaking event to the internal event handler. */
#include "psz_upper_v1.h"

void DwcMatch_HandleEvent(void *ctx)
{
    DwcMatch_HandleEventInternal(ctx);
}
