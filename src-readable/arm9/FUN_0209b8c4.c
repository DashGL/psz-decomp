// FUN_0209b8c4 - readable. matched: src/arm9/FUN_0209b8c4.c
/* Set a stage container object's respawn tick count from its sub-state mode, descriptor kind, and difficulty. */
#include <psz_ui_v5.h>

void StageContainerObj_InitRespawnTimer(StageContainerObj *obj)
{
    StageContainerDesc desc = *obj->desc_ptr;

    if (obj->sub_state->mode_param == 1) {
        if (!desc.container_kind)
            obj->respawn_ticks = STAGE_CONTAINER_TICKS_SPEC_A;
        else
            obj->respawn_ticks = STAGE_CONTAINER_TICKS_SPEC_B;
    } else if (g_StageDifficultyTable[STAGE_CONTAINER_DIFF_IDX] == 1)
        obj->respawn_ticks = STAGE_CONTAINER_TICKS_HARD;
    else if (g_StageDifficultyTable[STAGE_CONTAINER_DIFF_IDX] == 2)
        obj->respawn_ticks = STAGE_CONTAINER_TICKS_SHARD;
    else
        obj->respawn_ticks = STAGE_CONTAINER_TICKS_NORM;
}
