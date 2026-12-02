// FUN_020c340c - readable. matched: src/arm9/FUN_020c340c.c
/* Allocate a sprite slot from the sub-screen 2D sprite list. */
#include <psz_engine_v3.h>

u32 SubSpriteList_AllocSlot(u32 kind, u32 count)
{
    return SpriteList_AllocSlot(g_SubSpriteList, kind, count);
}
