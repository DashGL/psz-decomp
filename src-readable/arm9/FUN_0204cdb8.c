// FUN_0204cdb8 - readable. matched: src/arm9/FUN_0204cdb8.c
/* Allocate, construct, and initialize a combat combo trail object. */
#include <psz_stage_v3.h>

CombatComboTrailV3 *CombatComboTrail_Create(void *arg_a, void *arg_b, void *arg_c, void *arg_d, void *arg_e, void *arg_f)
{
    CombatComboTrailV3 *trail = psz_new(COMBAT_COMBO_TRAIL_SIZE);
    if (trail)
        trail = CombatComboTrail_CtorV3(trail);
    if (trail)
        CombatComboTrail_InitV3(trail, arg_a, arg_b, arg_c, arg_d, arg_e, arg_f);
    return trail;
}
