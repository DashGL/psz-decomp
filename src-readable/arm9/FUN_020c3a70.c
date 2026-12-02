// FUN_020c3a70 - readable. matched: src/arm9/FUN_020c3a70.c
/* Zero all 8 words of a VramNode descriptor. */
#include <psz_engine.h>

void VramNode_Zero(VramNode *node)
{
    node->prev = 0;
    node->next = 0;
    node->data_ptr = 0;
    node->byte_size = 0;
    node->offset = 0;
    node->tag = 0;
    node->status = 0;
    node->category = 0;
}
