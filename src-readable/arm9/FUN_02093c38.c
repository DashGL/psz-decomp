// FUN_02093c38 - readable. matched: src/arm9/FUN_02093c38.c
/* Resolve a text table entry for cursor->page_id and slot_idx and apply it to cursor. */
#include <psz_msg_ui.h>

int UiTextCursor_SelectSlot(UiTextCursor *cursor, int slot_idx)
{
    void *table = cursor->source_table;

    if (table == 0)
        return 0;
    return UiTextCursor_ApplyEntry(cursor, UiTextTable_GetEntryId(table, cursor->page_id, slot_idx));
}
