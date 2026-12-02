// FUN_020ac93c - readable. matched: src/arm9/FUN_020ac93c.c
/* Dispatch a primary action palette slot (0..2) with mode gating, button cooldowns, and failure SFX. */
#include <psz_ui_v6.h>

s32 ActionPalette_ExecPrimarySlot(FieldEnemyColObj *actor, s32 slot_idx, s32 input_mode)
{
    s32 action_kind = UiV6_ActionPaletteGetSlotKind(UiV6_ActionPaletteMgrGet(), slot_idx);

    if (action_kind < 0 || action_kind >= ACTION_PALETTE_KIND_LIMIT)
        return 0;
    if ((input_mode == 0 && g_ActionPaletteModeGate[action_kind]) ||
        (input_mode == 1 && !g_ActionPaletteModeGate[action_kind])) {
        s32 ran_ok = UiV6_ActionPaletteRunPrimary(actor, slot_idx);
        switch (slot_idx) {
        case 0:
            actor->slot_key_mask = ACTION_PALETTE_SLOT0_KEY;
            actor->slot_cd_0 = ACTION_PALETTE_COOLDOWN_VAL;
            if (g_ActionPaletteHasFailSfx[action_kind] && !ran_ok)
                UiV6_PlayUiSfx(0, ACTION_PALETTE_FAIL_SFX_ID, 0, 0, -1);
            break;
        case 1:
            actor->slot_key_mask = ACTION_PALETTE_SLOT1_KEY;
            actor->slot_cd_1 = ACTION_PALETTE_COOLDOWN_VAL;
            if (g_ActionPaletteHasFailSfx[action_kind] && !ran_ok)
                UiV6_PlayUiSfx(0, ACTION_PALETTE_FAIL_SFX_ID, 0, 0, -1);
            break;
        case 2:
            actor->slot_key_mask = ACTION_PALETTE_SLOT2_KEY;
            actor->slot_cd_2 = ACTION_PALETTE_COOLDOWN_VAL;
            if (g_ActionPaletteHasFailSfx[action_kind] && !ran_ok)
                UiV6_PlayUiSfx(0, ACTION_PALETTE_FAIL_SFX_ID, 0, 0, -1);
            break;
        }
        if (g_ActionPalettePassResult[action_kind])
            return ran_ok;
        actor->palette_state = ACTION_PALETTE_DEFAULT_STATE;
    }
    return 0;
}
