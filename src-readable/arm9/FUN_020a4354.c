// FUN_020a4354 - readable. matched: src/arm9/FUN_020a4354.c
/* Return 1 if the current top-level game state enables the 2D HUD overlay, else 0. */
#include <psz_hud_sys.h>

int HudSys_IsStateHudEnabled(void)
{
    switch (GameState_GetInfo()->current_state) {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 8:
    case 9:
    case 11:
    case 12:
    case 13:
    case 17:
    case 18:
        return 1;
    default:
        return 0;
    }
}
