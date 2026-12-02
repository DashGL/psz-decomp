// FUN_020942f4 - readable. matched: src/arm9/FUN_020942f4.c
/* Linearly search a QuestTableBank for a 56-byte row matching quest_id, or return NULL. */
#include <psz_msg_ui.h>

QuestTableRow *QuestTableBank_FindById(QuestTableBank *bank, int quest_id)
{
    if (quest_id >= 0) {
        if (bank->rows) {
            int row_idx;

            for (row_idx = 0; row_idx < bank->row_count; row_idx++) {
                QuestTableRow *row = &bank->rows[row_idx];

                if (row->quest_id == quest_id)
                    return row;
            }
        }
    }
    return 0;
}
