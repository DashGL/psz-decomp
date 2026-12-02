// FUN_0208bda0 - readable. matched: src/arm9/FUN_0208bda0.c
/* Lazily initialize and return the overlay-4 singleton object pointer. */
#include <psz_net_ext.h>

extern void *g_Overlay4Singleton;

void *Overlay4Singleton_Get(void)
{
    if (!g_Overlay4Singleton)
        Overlay4Singleton_Init();
    return g_Overlay4Singleton;
}
