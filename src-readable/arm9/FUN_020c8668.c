// FUN_020c8668 - readable. matched: src/arm9/FUN_020c8668.c
/* Pump the GameSpy Core GT2 socket when initialized, returning 3 if uninitialized. */
#include "psz_upper_v2.h"

u32 GsCore_Think(void)
{
    GsCoreState *core = GsCore_GetContext();
    if (!core->initialized)
        return GS_CORE_ERR_NOT_INIT;
    Gt2_ThinkSocket(core->socket);
    return 0;
}
