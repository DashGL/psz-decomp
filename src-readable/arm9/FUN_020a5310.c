// FUN_020a5310 - readable. matched: src/arm9/FUN_020a5310.c
/* Return 1 when the touch menu system is ready and no screen fade is currently active. */
#include <psz_ui_v2.h>

s32 HudOverlay_IsReadyForInput(HudOverlayState *overlay)
{
    if (!TouchMenu_IsSystemReady())
        return 0;
    if (!ScreenFade_IsAnyActive())
        return 1;
    return 0;
}
