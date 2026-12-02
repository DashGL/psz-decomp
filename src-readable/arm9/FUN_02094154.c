// FUN_02094154 - readable. matched: src/arm9/FUN_02094154.c
/* Construct a two-word quest state descriptor from the table category and row index. */
#include <psz_ui_v6.h>

void QuestStateDesc_BuildFromEntry(u32 *out_desc, QuestStateTableDesc *table_desc, s32 row_idx)
{
    QuestStateRow *row;

    if (table_desc->category == QUEST_DESC_CAT_DELEGATE) {
        UiV6_QuestStateDelegateCat8(out_desc, row_idx);
        return;
    }
    row = QuestStateDesc_FindRow(table_desc, row_idx);
    if (row) {
        UiV6_QuestStateWritePair(out_desc, table_desc->category, row->key);
        return;
    }
    UiV6_QuestStateWritePair(out_desc, QUEST_DESC_INVALID_VAL, QUEST_DESC_INVALID_VAL);
}
