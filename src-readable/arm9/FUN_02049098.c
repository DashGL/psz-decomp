// FUN_02049098 - readable. matched: src/arm9/FUN_02049098.c
/* Initialize an aura node, spawn its paired child aura, and sync visibility with the owner's Mag. */
#include <psz_stage_v5.h>

void AuraFx_InitWithChildAuraV5(AuraFxBaseV5 *fx, AtkDescFullV5 *desc, void *bind_arg)
{
    AtkDescFullV5 desc_copy;
    PlayerActorV5 *owner;
    AuraFxBaseV5 *child;

    AuraFx_InitCommonV5(fx, desc, 0);
    fx->sub_state = 0;
    FX_V5_ASSIGN_PTR(fx->sub_val_a, bind_arg);
    fx->sub_mode = 0;
    fx->sub_child = 0;
    AtkDesc_CopyFullV5(&desc_copy, desc);
    desc_copy.ext0 = 5;
    fx->sub_child = AuraFx_CreateChildAuraV5(&desc_copy, bind_arg);
    owner = BattleActor_FindByIdV5(fx->owner_id);
    if (owner && fx->sub_child && owner->equip_set) {
        if (MagEquip_IsActiveV5(owner->equip_set)) {
            child = fx->sub_child;
            child->flags &= ~FX_V5_FLAG_HIDDEN;
        } else {
            child = fx->sub_child;
            child->flags |= FX_V5_FLAG_HIDDEN;
        }
    }
}
