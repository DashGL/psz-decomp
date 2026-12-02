// FUN_0206e9ac - readable. matched: src/arm9/FUN_0206e9ac.c
/* Lazily allocate and construct the global LevelDataMgr singleton (0x1a4 bytes). */
#include <psz_field_ai.h>

extern LevelDataMgr *g_LevelDataMgr;

LevelDataMgr *LevelDataMgr_GetOrCreate(void)
{
    if (!g_LevelDataMgr) {
        LevelDataMgr *alloc = psz_new(sizeof(LevelDataMgr));

        if (alloc)
            alloc = LevelDataMgr_Ctor(alloc);
        g_LevelDataMgr = alloc;
        if (!alloc)
            return 0;
    }
    return g_LevelDataMgr;
}
