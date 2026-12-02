// FUN_02094190 - readable. matched: src/arm9/FUN_02094190.c
/* Return the indexed quest state row pointer when within bounds and not using delegated category 8. */
#include <psz_ui_v6.h>

QuestStateRow *QuestStateDesc_FindRow(QuestStateTableDesc *table_desc, s32 row_idx)
{
    if (table_desc->category == QUEST_DESC_CAT_DELEGATE)
        return 0;
    if (row_idx >= 0 && row_idx < table_desc->count)
        return &table_desc->rows[row_idx];
    return 0;
}
