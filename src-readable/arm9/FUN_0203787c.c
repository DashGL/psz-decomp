// FUN_0203787c - readable. matched: src/arm9/FUN_0203787c.c
/* Return the user_data word (+0x10) stored in a stage state node. */
#include <psz_stage_col.h>

s32 StageStateNode_GetUserData(StageStateNode *state_node)
{
    return state_node->user_data;
}
