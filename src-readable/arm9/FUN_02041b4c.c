// FUN_02041b4c - readable. matched: src/arm9/FUN_02041b4c.c
// Returns the large (selector == 0) or small (selector != 0) skybox backdrop handle set.

#include <psz_scene.h>

SceneSkyHandles *SceneLandManager_GetSkyHandles(SceneLandManager *mgr, int selector) {
    if (selector == 0)
        return &mgr->fp_large;
    else
        return &mgr->fp_small;
}
