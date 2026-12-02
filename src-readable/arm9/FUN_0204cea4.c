// FUN_0204cea4 - readable. matched: src/arm9/FUN_0204cea4.c
/* Destroy a combat combo trail object by releasing its collider handle. */
#include <psz_stage_v3.h>

CombatComboTrailV3 *CombatComboTrail_Dtor(CombatComboTrailV3 *trail)
{
    STAGE_V3_ASSIGN_VTABLE(trail->vtable, g_CombatComboTrailVtableV3);
    CombatComboTrail_ReleaseCol(trail);
    return trail;
}
