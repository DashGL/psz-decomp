// FUN_0208bdb8 - readable. matched: src/arm9/FUN_0208bdb8.c
/* Destroy and clear the global sub-HUD overlay singleton when present. */
#include <psz_ui_v4.h>

void SubHudOverlay_Destroy(void)
{
    void *overlay = g_SubHudSingleton;

    if (overlay) {
        SubHudOverlay_DeletePtr(overlay);
        g_SubHudSingleton = 0;
    }
}
