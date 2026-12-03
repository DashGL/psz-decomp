// FUN_02077800 - readable. matched: src/arm9/FUN_02077800.c
/* Construct the action palette HUD controller and populate its 2x3 action slots from the save profile or defaults. */
#include "psz_game_v8.h"

G8ActionPaletteHud *ActionPaletteHud_Ctor(G8ActionPaletteHud *hud)
{
    G8PaletteSlotPair *slot_ptr;
    int row, col;
    G8ProfilePaletteView *prof_view;
    G8PaletteHud_BaseCtor(hud);
    G8PaletteHud_InitSub(hud->sub_ctrl);
    hud->state_d4 = 0;
    slot_ptr = &hud->slots[0][0];
    do {
        slot_ptr->active = 0;
        slot_ptr->action_id = -1;
        ++slot_ptr;
    } while (slot_ptr < &hud->slots[2][0]);
    hud->field_108 = 0;
    hud->field_10c = 3;
    hud->field_110 = 0;
    hud->field_114 = 0;
    hud->field_118 = 0;
    hud->field_11c = 0;
    hud->field_120 = 0;
    hud->field_124 = 0;
    hud->field_128 = 0;
    hud->field_12c = 0;
    hud->field_130 = 0;
    hud->field_134 = 0;
    hud->field_138 = 1;
    if (G8SaveMgr_HasLoadedProfile(G8ActionMgr_Get()) == 1) {
        prof_view = G8_AS_PROFILE_PALETTE(G8ActionMgr_GetLocalSlot(G8ActionMgr_Get()));
        for (row = 0; row < 2; ++row) {
            for (col = 0; col < 3; ++col) {
                hud->slots[row][col].action_id = prof_view->slots[row][col].active;
                if (hud->slots[row][col].action_id != -1)
                    hud->slots[row][col].active = 1;
                else
                    hud->slots[row][col].active = 0;
            }
        }
    } else {
        G8PaletteDefaults def_tbl = g_G8PaletteDefaults;
        int def_row, def_col;
        for (def_row = 0; def_row < 2; ++def_row) {
            for (def_col = 0; def_col < 3; ++def_col) {
                hud->slots[def_row][def_col].action_id = def_tbl.ids[def_row][def_col];
                hud->slots[def_row][def_col].active = 1;
            }
        }
    }
    return hud;
}
