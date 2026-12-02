// FUN_020c3430 - readable. matched: src/arm9/FUN_020c3430.c
/* Release a sprite slot back to the sub-screen 2D sprite list. */
#include <psz_engine_v3.h>

u32 SubSpriteList_FreeSlot(u32 slot)
{
    return SpriteList_FreeSlot(g_SubSpriteList, slot);
}
