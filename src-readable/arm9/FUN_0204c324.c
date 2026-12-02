// FUN_0204c324 - readable. matched: src/arm9/FUN_0204c324.c
/* Release owned weapon FX children, run base destruction, and free the weapon actor. */
#include <psz_stage_v3.h>

WeaponActorV3 *WeaponActor_Delete(WeaponActorV3 *actor)
{
    STAGE_V3_ASSIGN_VTABLE(actor->base.vtable, g_WeaponActorVtableV3);
    if (actor->combo_trail) {
        CombatComboTrail_DeleteV3(actor->combo_trail);
        actor->combo_trail = 0;
    }
    if (actor->fx_holder) {
        WeaponFxHolder_VirtualDeleteV3(actor->fx_holder);
        actor->fx_holder = 0;
    }
    AuraFxBase_Dtor(&actor->base);
    psz_delete(actor);
    return actor;
}
