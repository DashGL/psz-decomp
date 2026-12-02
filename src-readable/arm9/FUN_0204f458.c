// FUN_0204f458 - readable. matched: src/arm9/FUN_0204f458.c
/* Release a MagRender instance through its virtual deleting destructor helper. */
#include <psz_combat.h>

void MagMgr_ReleaseRender(void *mag_mgr, MagRender *render)
{
    MagRender_VirtualDelete(render);
}
