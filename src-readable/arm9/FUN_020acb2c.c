// FUN_020acb2c - readable. matched: src/arm9/FUN_020acb2c.c
/* Dispatch a context-gated action palette slot (0..2) with conditional cooldown and failure SFX. */
#include <psz_ui_v6.h>

s32 ActionPalette_ExecContextSlot(FieldEnemyColObj *actor, s32 slot_idx, s32 input_mode)
{
    s32 action_kind = UiV6_ActionPaletteGetSlotKind(UiV6_ActionPaletteMgrGet(), slot_idx);

    if ((input_mode == 0 && g_ActionPaletteModeGate[action_kind]) ||
        (input_mode == 1 && !g_ActionPaletteModeGate[action_kind])) {
        s32 ran_ok = UiV6_ActionPaletteRunContext(actor, slot_idx);
        switch (slot_idx) {
        case 0:
            actor->slot_key_mask = ACTION_PALETTE_SLOT0_KEY;
            if (g_ActionPaletteHasCooldown[action_kind]) {
                actor->slot_cd_0 = ACTION_PALETTE_COOLDOWN_VAL;
                if (g_ActionPaletteHasFailSfx[action_kind] && !ran_ok)
                    UiV6_PlayUiSfx(0, ACTION_PALETTE_FAIL_SFX_ID, 0, 0, -1);
            }
            break;
        case 1:
            actor->slot_key_mask = ACTION_PALETTE_SLOT1_KEY;
            if (g_ActionPaletteHasCooldown[action_kind]) {
                actor->slot_cd_1 = ACTION_PALETTE_COOLDOWN_VAL;
                if (g_ActionPaletteHasFailSfx[action_kind] && !ran_ok)
                    UiV6_PlayUiSfx(0, ACTION_PALETTE_FAIL_SFX_ID, 0, 0, -1);
            }
            break;
        case 2:
            actor->slot_key_mask = ACTION_PALETTE_SLOT2_KEY;
            if (g_ActionPaletteHasCooldown[action_kind]) {
                actor->slot_cd_2 = ACTION_PALETTE_COOLDOWN_VAL;
                if (g_ActionPaletteHasFailSfx[action_kind] && !ran_ok)
                    UiV6_PlayUiSfx(0, ACTION_PALETTE_FAIL_SFX_ID, 0, 0, -1);
            }
            break;
        }
        if (g_ActionPalettePassResult[action_kind])
            return ran_ok;
        actor->palette_state = ACTION_PALETTE_DEFAULT_STATE;
    }
    return 0;
}
