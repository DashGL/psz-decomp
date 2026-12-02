// FUN_02077d58 - readable. matched: src/arm9/FUN_02077d58.c
/* Switch the active action palette bank unless any slot in the current bank is locked (3..4). */
#include <psz_gameplay_v5.h>

void ActionPalette_SwitchBank(VolatileActionPaletteUi *ui, u32 next_bank)
{
    u32 cur_bank = ui->active_bank;
    s32 can_switch = 1;
    s32 slot_idx;

    for (slot_idx = 0; slot_idx < PALETTE_SLOTS_PER_BANK; slot_idx++) {
        s32 slot_state = ui->banks[cur_bank][slot_idx].state;

        if (slot_state >= PALETTE_LOCK_STATE_MIN && slot_state <= PALETTE_LOCK_STATE_MAX)
            can_switch = 0;
    }
    if (can_switch)
        ui->active_bank = next_bank;
}
