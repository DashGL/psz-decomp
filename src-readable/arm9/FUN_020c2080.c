// FUN_020c2080 - readable. matched: src/arm9/FUN_020c2080.c
/* Flush the global SpriteManager singleton instance. */
#include <psz_engine_ext.h>

void SpriteMgr_FlushGlobal(void)
{
    SpriteMgr_Flush(g_SpriteMgrInstance);
}
