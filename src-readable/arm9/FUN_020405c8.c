// FUN_020405c8 - readable. matched: src/arm9/FUN_020405c8.c
/* Construct a stage spawn node with the default ROM spawn position and cleared flags. */
#include <psz_stage_v2.h>

StageSpawnNode *StageSpawnNode_Ctor(StageSpawnNode *node)
{
    node->pos = g_DefaultSpawnPos;
    node->yaw = 0;
    node->active = 0;
    return node;
}
