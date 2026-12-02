// FUN_0208882c - readable. matched: src/arm9/FUN_0208882c.c
/* Test whether the UI panel input buttons satisfy the active hold/edge condition for the given mode. */
#include <psz_ui_v6.h>

s32 UiPanelInput_TestEdgeMode(UiPanelInputState *input, s32 nav_mode)
{
    if (nav_mode == UI_PANEL_INPUT_MODE_PRIMARY) {
        if (UiV6_InputIsHeld(input->primary_btn))
            return 1;
    } else if (nav_mode == UI_PANEL_INPUT_MODE_COMBO_A) {
        if (UiV6_InputIsHeld(input->primary_btn)) {
            if (UiV6_InputIsHeld(input->combo_left) && UiV6_InputIsHeld(input->combo_right) &&
                UiV6_InputIsTriggered(input->combo_left) && UiV6_InputIsTriggered(input->combo_right))
                return 1;
            if ((!UiV6_InputIsHeld(input->combo_right) && UiV6_InputIsTriggered(input->combo_right)) ||
                (UiV6_InputIsHeld(input->combo_left) && UiV6_InputIsTriggered(input->combo_left)))
                return 1;
        }
    } else if (nav_mode == UI_PANEL_INPUT_MODE_COMBO_B) {
        if (UiV6_InputIsHeld(input->combo_left) && UiV6_InputIsHeld(input->combo_right) &&
            UiV6_InputIsTriggered(input->combo_left) && UiV6_InputIsTriggered(input->combo_right))
            return 0;
        if ((!UiV6_InputIsHeld(input->combo_left) && UiV6_InputIsTriggered(input->combo_left)) ||
            (UiV6_InputIsHeld(input->combo_right) && UiV6_InputIsTriggered(input->combo_right)))
            return 1;
    } else if (nav_mode == UI_PANEL_INPUT_MODE_COMBO_C) {
        if (!UiV6_InputIsHeld(input->combo_left) && !UiV6_InputIsHeld(input->combo_right) &&
            UiV6_InputIsTriggered(input->combo_left) && UiV6_InputIsTriggered(input->combo_right))
            return 0;
        if ((!UiV6_InputIsHeld(input->combo_right) && UiV6_InputIsTriggered(input->combo_right)) ||
            (UiV6_InputIsHeld(input->combo_left) && UiV6_InputIsTriggered(input->combo_left)))
            return 1;
    } else if (nav_mode == UI_PANEL_INPUT_MODE_SECONDARY) {
        if (UiV6_InputIsHeld(input->secondary_btn))
            return 1;
    }
    return 0;
}
