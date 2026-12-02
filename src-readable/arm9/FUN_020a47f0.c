// FUN_020a47f0 - readable. matched: src/arm9/FUN_020a47f0.c
/* Return 1 if the specified party HUD slot (0..3) has a bound member entry, else 0. */
#include <psz_hud_sys.h>

int PartyHud_IsSlotOccupied(const PartyHudPanel *panel, int slot_idx)
{
    if (slot_idx >= 0 && slot_idx < HUD_PARTY_SLOT_COUNT) {
        if (panel->members[slot_idx])
            return 1;
        return 0;
    }
    return 0;
}
