// FUN_020a49dc - readable. matched: src/arm9/FUN_020a49dc.c
/* Return the fixed VRAM base address constant (0x10018) for the HUD panel. */
#include <psz_hud_sys.h>

u32 HudPanel_GetVramBase(void)
{
    return HUD_PANEL_VRAM_BASE;
}
