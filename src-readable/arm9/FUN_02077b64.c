// FUN_02077b64 - readable. matched: src/arm9/FUN_02077b64.c
/* Populate the 2x3 action palette UI banks from the active character save's saved slots. */
#include <psz_gameplay_v5.h>

void ActionPalette_LoadFromSave(ActionPaletteUi *ui)
{
    if (SaveMgr_HasActiveChar(SaveMgr_GetInstance())) {
        CharSavePaletteLoadView *save_view = GP5_AS_PALETTE_LOAD_VIEW(SaveMgr_GetActiveCharSave(SaveMgr_GetInstance()));
        s32 bank_idx;
        s32 slot_idx;

        for (bank_idx = 0; bank_idx < PALETTE_BANK_COUNT; bank_idx++) {
            for (slot_idx = 0; slot_idx < PALETTE_SLOTS_PER_BANK; slot_idx++) {
                ui->banks[bank_idx][slot_idx].action_id = save_view->slots[bank_idx][slot_idx].state;
                if (ui->banks[bank_idx][slot_idx].action_id != PALETTE_SLOT_EMPTY)
                    ui->banks[bank_idx][slot_idx].state = 1;
                else
                    ui->banks[bank_idx][slot_idx].state = 0;
            }
        }
    }
}
