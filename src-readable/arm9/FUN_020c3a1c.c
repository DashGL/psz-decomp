// FUN_020c3a1c - readable. matched: src/arm9/FUN_020c3a1c.c
/* Return the global VramNodePool singleton instance pointer. */
#include <psz_engine.h>

void *VramNodePool_GetInstance(void)
{
    return g_VramNodePool;
}
