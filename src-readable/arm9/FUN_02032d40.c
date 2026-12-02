// FUN_02032d40 - readable. matched: src/arm9/FUN_02032d40.c
/* Check whether the player can trigger a stage warp based on mode, restrictions, and distance. */
#include <psz_stage_v5.h>

#ifdef __cplusplus
extern "C" {
#endif

int StageMapMgr_CanWarpV5(StageAreaWarpCppV5 *area)
{
    if (StageArea_IsModeIdleV5(area))
        return 0;
    if (StageMapRecord_IsRestrictedV5(StageAreaMgr_GetRecordV5(area)))
        return 0;
    if (StageAreaMgr_GetRecordV5(area).GetMode() == STAGE_MAP_MODE_TOWER)
        return 0;
    if (StageArea_IsModeFieldV5(area)) {
        StageVec3CppV5 saved_pos;
        if (StageArea_GetSavedPosV5(area, &saved_pos)) {
            StagePlayerPosCppV5 *player = g_StageLocalPlayerV5;
            if (player) {
                const StageVec3CppV5 &cur_pos = player->pos;
                if (StageVec3_MagCppV5(cur_pos - saved_pos) <= STAGE_WARP_MIN_DIST)
                    return 0;
            }
        }
    }
    return 1;
}

#ifdef __cplusplus
}
#endif
