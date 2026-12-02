// FUN_020a4888 - readable. matched: src/arm9/FUN_020a4888.c
/* Refresh all four party HUD text slots using either status lines or HP lines. */
#include <psz_hud_sys.h>

void PartyHud_RefreshAllSlots(PartyHudPanel *panel, int show_status)
{
    int slot_idx = 0;
    PartyHudLine12 *hp_row = panel->hp_lines;
    PartyHudLine20 *status_row = panel->status_lines;

    for (; slot_idx < HUD_PARTY_SLOT_COUNT; slot_idx++) {
        PartyMemberInfo *member = panel->members[slot_idx];
        if (member) {
            if (show_status)
                PartyHud_RenderSlotText(panel, slot_idx, member->name_buf, &status_row[slot_idx]);
            else
                PartyHud_RenderSlotText(panel, slot_idx, member->name_buf, &hp_row[slot_idx]);
        }
    }
}
