// FUN_02032a58 - readable. matched: src/arm9/FUN_02032a58.c
/* Clear the active bit in AreaManagerState::area_flags and return mgr. */
#include <psz_scene.h>

AreaManagerState *AreaManager_ClearActiveFlag(AreaManagerState *mgr)
{
    mgr->area_flags &= ~AREA_FLAG_ACTIVE;
    return mgr;
}
