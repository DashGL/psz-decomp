// FUN_02098e04 - readable. matched: src/arm9/FUN_02098e04.c
/* Initialize an NPC task node with its task identifier, owner reference, and cleared state word. */
#include <psz_ui_v5.h>

NpcTaskNode *NpcTaskNode_Init(NpcTaskNode *node, u32 task_id, u32 owner_ref)
{
    node->task_id = task_id;
    node->counter = 0;
    node->owner_ref = owner_ref;
    node->flags = 0;
    Ui_CpuClearFast(&node->state_word, NPC_TASK_STATE_BYTES);
    return node;
}
