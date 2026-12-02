// FUN_020c33f8 - readable. matched: src/arm9/FUN_020c33f8.c
/* Allocate a sprite slot from the main-screen 2D sprite list. */
#include <psz_engine_v3.h>

u32 MainSpriteList_AllocSlot(u32 kind, u32 count)
{
    return SpriteList_AllocSlot(g_MainSpriteList, kind, count);
}
