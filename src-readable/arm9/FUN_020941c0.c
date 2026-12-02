// FUN_020941c0 - readable. matched: src/arm9/FUN_020941c0.c
/* Classify a type-3 quest progress node by adjacent type-3 neighbors (2=prev, 1=next, 0=other). */
#include <psz_msg_ui.h>

int QuestProgress_ClassifyNode(void *progress_table, int node_idx)
{
    QuestProgressNode *curr_node = QuestProgressTable_GetNode(progress_table, node_idx);
    QuestProgressNode *prev_node, *next_node;
    int has_prev, has_next;

    if (!curr_node)
        return 0;
    if (curr_node->node_type != QUEST_PROGRESS_TYPE_SPECIAL)
        return 0;
    prev_node = QuestProgressTable_GetNode(progress_table, node_idx - 1);
    next_node = QuestProgressTable_GetNode(progress_table, node_idx + 1);
    has_prev = MsgUi_BoolEnum(prev_node && prev_node->node_type == QUEST_PROGRESS_TYPE_SPECIAL);
    has_next = MsgUi_BoolEnum(next_node && next_node->node_type == QUEST_PROGRESS_TYPE_SPECIAL);
    if (has_prev)
        return 2;
    if (has_next)
        return 1;
    return 0;
}
