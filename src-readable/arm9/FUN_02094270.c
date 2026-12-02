// FUN_02094270 - readable. matched: src/arm9/FUN_02094270.c
/* Return the total node count in a QuestProgressDesc embedded node_table. */
#include <psz_msg_ui.h>

int QuestProgress_GetNodeCount(QuestProgressDesc *progress)
{
    return QuestProgressTable_GetCount(progress->node_table);
}
