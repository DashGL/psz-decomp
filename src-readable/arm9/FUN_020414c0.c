// FUN_020414c0 - readable. matched: src/arm9/FUN_020414c0.c
// Lazily allocates and constructs the 68-byte SceneLandManager singleton.

#include <psz_scene.h>

extern SceneLandManager *g_SceneLandManager;

void SceneLandManager_Create(void) {
    if (!g_SceneLandManager) {
        SceneLandManager *mgr = psz_new(sizeof(*mgr));
        if (mgr)
            mgr = SceneLandManager_Ctor(mgr);
        g_SceneLandManager = mgr;
    }
}
