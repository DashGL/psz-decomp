// FUN_020c3a84 - readable. matched: src/arm9/FUN_020c3a84.c
/* Reset a VramNode descriptor to empty and mark its category as free (3). */
#include <psz_engine.h>

void VramNode_Reset(VramNode *node)
{
    node->next = 0;
    node->prev = 0;
    node->byte_size = 0;
    node->data_ptr = 0;
    node->offset = 0;
    node->tag = 0;
    node->status = 0;
    node->category = VRAM_NODE_CAT_FREE;
}
