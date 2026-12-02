// FUN_020c3420 - readable. matched: src/arm9/FUN_020c3420.c
/* Release a sprite slot back to the main-screen 2D sprite list. */
#include <psz_engine_v3.h>

u32 MainSpriteList_FreeSlot(u32 slot)
{
    return SpriteList_FreeSlot(g_MainSpriteList, slot);
}
