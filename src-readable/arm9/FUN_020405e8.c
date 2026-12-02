// FUN_020405e8 - readable. matched: src/arm9/FUN_020405e8.c
/* Zero a stage spawn node's position vector, yaw angle, and active flag. */
#include <psz_stage_v2.h>

void StageSpawnNode_Reset(StageSpawnNode *node)
{
    StageSpawnNode_ZeroPos(&node->pos);
    node->yaw = 0;
    node->active = 0;
}
