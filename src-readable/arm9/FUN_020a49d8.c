// FUN_020a49d8 - readable. matched: src/arm9/FUN_020a49d8.c
/* Return the current state word from a HUD panel base object. */
#include <psz_hud_sys.h>

int HudPanel_GetState(const HudPanelBase *panel)
{
    return panel->panel_state;
}
