// FUN_020a5330 - readable. matched: src/arm9/FUN_020a5330.c
/* Select a PictoChat toolbar button and deselect any sibling buttons sharing the same radio group. */
#include <psz_ui_v5.h>

void PictoChatToolbar_SelectButton(PictoChatToolbar *toolbar, s32 btn_idx)
{
    PictoChatBtnRec *target_btn = &toolbar->buttons[btn_idx];
    s32 other_idx;

    if (target_btn->radio_group >= 0) {
        for (other_idx = 0; other_idx < toolbar->button_count; other_idx++) {
            if (other_idx != btn_idx) {
                s8 other_group = toolbar->buttons[other_idx].radio_group;
                if (other_group == target_btn->radio_group)
                    PictoChatToolbar_DeselectItem(toolbar, target_btn, &toolbar->item_states[other_idx]);
            }
        }
    }
    toolbar->active_btn = UI_TO_S16(btn_idx);
    PictoChatToolbar_SelectItem(toolbar, target_btn, &toolbar->item_states[btn_idx]);
}
