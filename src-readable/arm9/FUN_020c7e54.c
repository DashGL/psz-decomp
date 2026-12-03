// FUN_020c7e54 - readable. matched: src/arm9/FUN_020c7e54.c
/* Return a pointer to the global GameSpy Core runtime context. */
#include "psz_upper_v1.h"

GsCoreContext *GsCore_GetContext(void)
{
    return &g_GsCoreContext;
}
