// FUN_0205aa24 - readable. matched: src/arm9/FUN_0205aa24.c
/* Run overlay destructors via FSi_EndOverlay and report successful image unload. */
#include "psz_nitro_arm_v3.h"

int FS_UnloadOverlayImage(FSOverlayInfo *ov)
{
    FSi_EndOverlay(ov);
    return TRUE;
}
