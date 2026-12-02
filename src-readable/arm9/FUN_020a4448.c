// FUN_020a4448 - readable. matched: src/arm9/FUN_020a4448.c
/* Return the global 2D HUD system status flag. */
#include <psz_hud_sys.h>

int HudSys_GetGlobalState(void)
{
    return g_HudGlobalFlag[0];
}
