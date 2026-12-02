// FUN_0209427c - readable. matched: src/arm9/FUN_0209427c.c
/* Classify node_idx in a QuestProgressDesc embedded node_table via QuestProgress_ClassifyNode. */
#include <psz_msg_ui.h>

int QuestProgress_GetNodeClass(QuestProgressDesc *progress, int node_idx)
{
    return QuestProgress_ClassifyNode(progress->node_table, node_idx);
}
