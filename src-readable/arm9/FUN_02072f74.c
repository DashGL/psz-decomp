// FUN_02072f74 - readable. matched: src/arm9/FUN_02072f74.c
/* Zero a 340-byte lobby record and mark all four party slot IDs invalid. */
#include <psz_action_ui.h>

void LobbyRecord_Reset(LobbyRecord *record)
{
    int slot_idx;

    MI_CpuFill8(record, 0, LOBBY_RECORD_BYTES);
    for (slot_idx = 0; slot_idx < LOBBY_SLOT_COUNT; slot_idx++)
        record->slot_ids[slot_idx] = LOBBY_SLOT_ID_INVALID;
}
