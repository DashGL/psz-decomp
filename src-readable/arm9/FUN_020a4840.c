// FUN_020a4840 - readable. matched: src/arm9/FUN_020a4840.c
/* Clear a party HUD slot's text box and render its primary and optional secondary lines. */
#include <psz_hud_sys.h>

void PartyHud_RenderSlotText(PartyHudPanel *panel, int slot_idx, void *primary_text, void *secondary_text)
{
    if (slot_idx >= 0 && slot_idx < HUD_PARTY_SLOT_COUNT && panel->text_boxes[slot_idx]) {
        void *box_ptr;
        HudTextBox_Clear(panel->text_boxes[slot_idx], 0);
        HudTextBox_DrawPrimary(panel->text_boxes[slot_idx], primary_text, 0, 0, 2);
        box_ptr = panel->text_boxes[slot_idx];
        if (secondary_text)
            HudTextBox_DrawSecondary(box_ptr, secondary_text, 0, 12, 2);
    }
}
