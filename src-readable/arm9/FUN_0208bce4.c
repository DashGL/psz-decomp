// FUN_0208bce4 - readable. matched: src/arm9/FUN_0208bce4.c
/* Return the singleton HudTextOverlay instance pointer. */
#include <psz_net_ext.h>

extern HudTextOverlay *g_HudTextOverlay;

HudTextOverlay *HudTextOverlay_GetInstance(void)
{
    return g_HudTextOverlay;
}
