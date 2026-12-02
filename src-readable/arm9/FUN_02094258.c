// FUN_02094258 - readable. matched: src/arm9/FUN_02094258.c
/* Build a progress descriptor from the embedded node_table of QuestProgressDesc at node_idx. */
#include <psz_msg_ui.h>

void QuestProgress_BuildDesc(void *out_desc, QuestProgressDesc *progress, int node_idx)
{
    QuestProgressTable_BuildDesc(out_desc, progress->node_table, node_idx);
}
