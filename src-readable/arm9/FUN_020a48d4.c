// FUN_020a48d4 - readable. matched: src/arm9/FUN_020a48d4.c
/* Advance the party HUD display cycle, alternating between status and HP every 90 frames. */
#include <psz_hud_sys.h>

void PartyHud_UpdateCycle(PartyHudPanel *panel)
{
    switch (panel->cycle_phase) {
    case 0:
        PartyHud_InitSlots(panel);
        panel->cycle_phase = 1;
        break;
    case 1:
    case 2:
        panel->cycle_timer++;
        if (panel->cycle_timer >= HUD_PARTY_CYCLE_FRAMES) {
            panel->cycle_timer = 0;
            panel->cycle_phase = (panel->cycle_phase == 1) ? 2 : 1;
            PartyHud_RefreshAllSlots(panel, Hud_BoolEnum(panel->cycle_phase == 1));
        }
        break;
    }
}
