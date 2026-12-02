// FUN_020bf12c - readable. matched: src/arm9/FUN_020bf12c.c
/* Return the global 2D collision pool singleton pointer. */
#include <psz_engine_ext.h>

void *ColPool_GetInstance(void)
{
    return g_ColPoolInstance;
}
