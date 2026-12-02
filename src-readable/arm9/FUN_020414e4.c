// FUN_020414e4 - readable. matched: src/arm9/FUN_020414e4.c
// Unloads and destroys the global SceneLandManager singleton.

#include <psz_scene.h>

extern SceneLandManager *g_SceneLandManager;

void SceneLandManager_Destroy(void) {
    SceneLandManager *mgr = g_SceneLandManager;
    if (mgr) {
        if (mgr) {
            SceneLandManager_UnloadRoom(mgr);
            g_SceneLandManager = 0;
            psz_delete(mgr);
        }
        g_SceneLandManager = 0;
    }
}
