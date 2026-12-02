// FUN_02094264 - readable. matched: src/arm9/FUN_02094264.c
/* Return the indexed QuestProgressNode from a QuestProgressDesc embedded node_table. */
#include <psz_msg_ui.h>

QuestProgressNode *QuestProgress_GetNode(QuestProgressDesc *progress, int node_idx)
{
    return QuestProgressTable_GetNode(progress->node_table, node_idx);
}
