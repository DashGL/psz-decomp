// FUN_0204ceb8 - readable. matched: src/arm9/FUN_0204ceb8.c
/* Destroy a combat combo trail object and free its heap allocation. */
#include <psz_stage_v3.h>

CombatComboTrailV3 *CombatComboTrail_Delete(CombatComboTrailV3 *trail)
{
    STAGE_V3_ASSIGN_VTABLE(trail->vtable, g_CombatComboTrailVtableV3);
    CombatComboTrail_ReleaseCol(trail);
    psz_delete(trail);
    return trail;
}
