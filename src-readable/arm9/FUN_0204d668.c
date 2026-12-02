// FUN_0204d668 - readable. matched: src/arm9/FUN_0204d668.c
/* Release the active collider handle on a combat combo trail if allocated. */
#include <psz_stage_v3.h>

void CombatComboTrail_ReleaseCol(CombatComboTrailV3 *trail)
{
    s32 col_id = trail->col_handle;
    if (col_id != STAGE_V3_HANDLE_NONE) {
        ColliderMgr_ReleaseHandleV3(ColliderMgr_GetInstanceV3(), col_id);
        trail->col_handle = STAGE_V3_HANDLE_NONE;
    }
}
