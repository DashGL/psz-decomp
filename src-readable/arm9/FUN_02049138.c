// FUN_02049138 - readable. matched: src/arm9/FUN_02049138.c
/* Toggle visibility on an aura node and its alternate/child/auxiliary sub-nodes based on Mag state. */
#include <psz_stage_v5.h>

void AuraFx_SetVisibilityTreeV5(AuraFxBaseV5 *fx, s32 enabled)
{
    AuraFxBaseV5 *alt_node;
    AuraFxBaseV5 *child_node;
    AuraFxBaseV5 *aux_node;

    AuraFx_SetEnabledV5(fx, enabled);
    alt_node = fx->sub_alt;
    if (alt_node) {
        AuraFx_SetEnabledV5(alt_node, enabled);
        if (enabled)
            fx->flags |= FX_V5_FLAG_HIDDEN;
    }
    if (enabled) {
        PlayerActorV5 *owner = BattleActor_FindByIdV5(fx->owner_id);
        if (owner) {
            child_node = fx->sub_child;
            if (child_node) {
                PlayerEquipSetV5 *equip = owner->equip_set;
                if (equip) {
                    if (MagEquip_IsActiveV5(equip)) {
                        child_node = fx->sub_child;
                        child_node->flags &= ~FX_V5_FLAG_HIDDEN;
                        aux_node = fx->sub_aux;
                        if (aux_node) {
                            aux_node->flags &= ~FX_V5_FLAG_HIDDEN;
                            child_node = fx->sub_child;
                            child_node->flags |= FX_V5_FLAG_HIDDEN;
                        }
                    } else {
                        child_node = fx->sub_child;
                        child_node->flags |= FX_V5_FLAG_HIDDEN;
                    }
                } else
                    child_node->flags |= FX_V5_FLAG_HIDDEN;
            }
        }
    } else {
        child_node = fx->sub_child;
        if (child_node)
            child_node->flags |= FX_V5_FLAG_HIDDEN;
        aux_node = fx->sub_aux;
        if (aux_node)
            aux_node->flags |= FX_V5_FLAG_HIDDEN;
    }
}
