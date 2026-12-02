// FUN_02041b2c - readable. matched: src/arm9/FUN_02041b2c.c
// Returns the sub-parameter table pointer from the loaded /lnd/pr header, or NULL.

#include <psz_scene.h>

void *SceneLandManager_GetSubParam(SceneLandManager *mgr) {
    SceneLandParam *param = mgr->land_param;
    if (param) {
        void *sub = param->sub_param;
        if (sub)
            return sub;
    }
    return 0;
}
