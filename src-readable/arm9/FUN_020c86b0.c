// FUN_020c86b0 - readable. matched: src/arm9/FUN_020c86b0.c
/* Return the GameSpy Core listening port when initialized, or 0 otherwise. */
#include "psz_upper_v2.h"

u32 GsCore_GetListenPort(void)
{
    GsCoreState *core = GsCore_GetContext();
    if (core->initialized)
        return core->listen_port;
    return 0;
}
