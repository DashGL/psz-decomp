// FUN_020a5298 - readable. matched: src/arm9/FUN_020a5298.c
/* Copy a 768-byte HUD palette block and 4 trailing metadata bytes into global cache. */
#include <psz_hud_sys.h>

void HudPaletteCache_Store(void *unused_ctx, const HudPaletteInput *src_palette)
{
    g_HudPaletteCache = src_palette->body;
    g_HudPaletteTail[0] = src_palette->tail[0];
    g_HudPaletteTail[1] = src_palette->tail[1];
    g_HudPaletteTail[2] = src_palette->tail[2];
    g_HudPaletteTail[3] = src_palette->tail[3];
}
