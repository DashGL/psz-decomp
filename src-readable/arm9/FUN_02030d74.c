// FUN_02030d74 - readable. matched: src/arm9/FUN_02030d74.c
/* Initialize a stage handle node with its vtable, handle value, and zeroed state. */
#include <psz_stage_v2.h>

StageHandleNode *StageHandleNode_Init(StageHandleNode *node, u32 handle_val)
{
    node->vtable = g_StageHandleNodeVtable;
    node->handle = handle_val;
    node->state = 0;
    return node;
}
