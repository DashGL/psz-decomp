// FUN_02033290 - readable. matched: src/arm9/FUN_02033290.c
/* Construct a stage flag node's area coordinate and reset its tag and state fields. */
#include <psz_stage_ext.h>

StageFlagNode *StageFlagNode_Init(StageFlagNode *node)
{
    StageExt_AreaCoordCtor(node);
    node->tag_id = STAGE_EXT_SENTINEL_NONE;
    node->state_a = 0;
    node->state_b = 0;
    return node;
}
