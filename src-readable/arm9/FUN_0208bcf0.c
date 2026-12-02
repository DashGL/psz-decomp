// FUN_0208bcf0 - readable. matched: src/arm9/FUN_0208bcf0.c
/* Lazily allocate and construct the 88-byte singleton HudTextOverlay instance. */
#include <psz_net_ext.h>

extern HudTextOverlay *g_HudTextOverlay;

void HudTextOverlay_Create(void)
{
    if (!g_HudTextOverlay) {
        HudTextOverlay *overlay = psz_new(HUD_OVERLAY_OBJ_SIZE);

        if (overlay)
            overlay = HudTextOverlay_Ctor(overlay);
        g_HudTextOverlay = overlay;
    }
}
