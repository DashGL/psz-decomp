// FUN_020325cc - readable. matched: src/arm9/FUN_020325cc.c
/* Per-frame AreaManager update: run block-clear/portal checks in field and update fog. */
#include <psz_scene.h>

#ifdef __cplusplus
extern "C" {
#endif

extern StageFogState *g_StageFogState;
extern void FUN_02032660(AreaManagerState *mgr);

void AreaManager_Update(AreaManagerState *mgr)
{
    int in_field = AreaMgr_IsFieldBool(mgr);

    if (in_field) {
        int is_active = AreaMgr_IsActiveBool(mgr);
        if (is_active) {
            AreaManager_CheckBlockClear(mgr);
            FUN_02032660(mgr);
        }
    }
    StageFog_Update(g_StageFogState, mgr);
}

#ifdef __cplusplus
}
#endif
