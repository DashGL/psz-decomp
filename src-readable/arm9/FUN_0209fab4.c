// FUN_0209fab4 - readable. matched: src/arm9/FUN_0209fab4.c
/* Allocate and construct a 92-byte WorldFxPortal instance with its initialization argument. */
#include <psz_net_ext.h>

void *WorldFxPortal_Create(void *init_arg)
{
    void *portal = psz_new(WORLD_FX_PORTAL_SIZE);

    if (portal)
        portal = WorldFxPortal_Ctor(portal, init_arg);
    return portal;
}
