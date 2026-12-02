// FUN_0204c2a4 - readable. matched: src/arm9/FUN_0204c2a4.c
/* Construct a stage weapon effect actor with cleared child pointers and item entry. */
#include <psz_stage_v3.h>

WeaponActorV3 *WeaponActor_Ctor(WeaponActorV3 *actor)
{
    FxNode_InitBaseV3(actor);
    STAGE_V3_ASSIGN_VTABLE(actor->base.vtable, g_WeaponActorVtableV3);
    actor->weapon_flags = 0;
    actor->state_word = 0;
    actor->combo_trail = 0;
    actor->fx_holder = 0;
    actor->anim_state = 0;
    BattleItemEntry_ClearV3(actor->item_entry);
    return actor;
}
