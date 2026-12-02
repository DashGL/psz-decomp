// FUN_020324b0 - readable. matched: src/arm9/FUN_020324b0.c
/* Zero the flags, state, and four entry words of an AreaWarpState record. */
#include <psz_scene.h>

void AreaWarpState_Reset(AreaWarpState *warp)
{
    int slot;

    warp->flags = 0;
    warp->state = 0;
    for (slot = 0; slot < AREA_WARP_ENTRY_COUNT; slot++)
        warp->entries[slot] = 0;
}
