// FUN_020a14c4 - readable. matched: src/arm9/FUN_020a14c4.c
/* Increment the clear count (capped at 9999) for a matching area ID and difficulty. */
#include <psz_hud_sys.h>

void AreaClearLedger_Increment(AreaClearLedger *ledger, int area_id, int diff_idx)
{
    int entry_idx;

    if (diff_idx < 0 || diff_idx > AREA_CLEAR_DIFF_MAX)
        return;
    if (LocalPlayer_IsHardMode(g_LocalPlayerInfo))
        area_id -= AREA_CLEAR_ID_OFFSET;
    for (entry_idx = 0; entry_idx < AREA_CLEAR_TABLE_LEN; entry_idx++) {
        if (area_id == g_AreaIdTable.ids[entry_idx]) {
            s16 *counts_row = ledger->counts[diff_idx];
            if (counts_row[entry_idx] < AREA_CLEAR_COUNT_CAP)
                counts_row[entry_idx]++;
            return;
        }
    }
}
