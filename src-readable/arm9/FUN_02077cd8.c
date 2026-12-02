// FUN_02077cd8 - readable. matched: src/arm9/FUN_02077cd8.c
/* Assign an action ID to a palette bank/slot and persist the updated slot to character save. */
#include <psz_gameplay_v5.h>

void ActionPalette_SetSlot(ActionPaletteUi *ui, s32 action_id, s32 bank_idx, s32 slot_idx)
{
    if (action_id == PALETTE_SLOT_EMPTY)
        ui->banks[bank_idx][slot_idx].state = 0;
    else
        ui->banks[bank_idx][slot_idx].state = 1;
    ui->banks[bank_idx][slot_idx].action_id = action_id;
    if (ui->selected_action) {
        if (!action_id)
            return;
        ui->selected_action = action_id;
    }
    if (action_id && SaveMgr_HasActiveChar(SaveMgr_GetInstance())) {
        CharSaveProfile *save = SaveMgr_GetActiveCharSave(SaveMgr_GetInstance());

        save->palette_slots[bank_idx][slot_idx].action_id = action_id;
        save->palette_slots[bank_idx][slot_idx].state = ui->banks[bank_idx][slot_idx].state;
    }
}
