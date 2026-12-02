// FUN_02041bb8 - readable. matched: src/arm9/FUN_02041bb8.c
// Returns the room flags halfword from /lnd/pr, or 0x7fff if no land parameter is loaded.

#include <psz_scene.h>

u32 SceneLandManager_GetRoomFlags(SceneLandManager *mgr) {
    SceneLandParam *param = mgr->land_param;
    if (param)
        return param->room_flags;
    return SCENE_ROOM_FLAG_NONE;
}
