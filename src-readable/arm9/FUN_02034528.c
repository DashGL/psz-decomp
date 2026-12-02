// FUN_02034528 - readable. matched: src/arm9/FUN_02034528.c
/* Bind slot data into the stage scene manager's embedded resource table. */
#include <psz_stage_v2.h>

void StageScene_BindSlotData(StageSceneMgrV2 *scene, s32 index, void *data, s32 value)
{
    ResourceTable_BindSlot(&scene->resource_table, index, data, value);
}
