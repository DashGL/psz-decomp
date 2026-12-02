// FUN_020c3220 - readable. matched: src/arm9/FUN_020c3220.c
/* Commit the main and/or sub 2D sprite lists to OAM whenever each screen engine is active. */
#include <psz_engine_v3.h>

void SpriteMgr_CommitActiveLists(void)
{
    if (g_SpriteEngineActive[2] == 1)
        SpriteList_CommitOam(g_MainSpriteList);
    if (g_SpriteEngineActive[0] == 1)
        SpriteList_CommitOam(g_SubSpriteList);
}
