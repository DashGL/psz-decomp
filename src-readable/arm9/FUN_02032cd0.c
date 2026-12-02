// FUN_02032cd0 - readable. matched: src/arm9/FUN_02032cd0.c
/* Return 1 when the current area transition should play the area-intro sequence. */
#include <psz_scene.h>

int AreaManager_ShouldPlayIntro(AreaManagerState *mgr)
{
    if (AreaTrans_IsValid(&mgr->curr_trans)) {
        if (AreaTrans_IsReturn(&mgr->curr_trans))
            return !AreaCoord_Equals(AreaMgr_CurrCoordPtr(mgr), &mgr->coord_a);
        if (AreaCoord_EqualsBlock(AreaMgr_CurrCoordPtr(mgr), &mgr->prev_coord))
            return 0;
        return mgr->sub_zone != 0;
    }
    return 0;
}
