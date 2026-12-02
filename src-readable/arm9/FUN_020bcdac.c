// FUN_020bcdac - readable. matched: src/arm9/FUN_020bcdac.c
/* Store the node value field in a SpatialNode and return 1. */
#include <psz_engine_ext.h>

s32 SpatialNode_SetValue(SpatialNode *node, u32 node_val)
{
    node->value = node_val;
    return 1;
}
