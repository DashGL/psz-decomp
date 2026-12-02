// FUN_020a52d4 - readable. matched: src/arm9/FUN_020a52d4.c
/* Return a pointer to the global 768-byte HUD palette cache buffer. */
#include <psz_hud_sys.h>

void *HudPaletteCache_GetPtr(void)
{
    return &g_HudPaletteCache;
}
