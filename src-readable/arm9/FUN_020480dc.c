// FUN_020480dc - readable. matched: src/arm9/FUN_020480dc.c
/* Tick an aura effect and emit a hand-bone tech burst attack event aligned to its owner actor. */
#include <psz_stage_v5.h>

s32 AuraFx_SpawnHandTechBurstV5(AuraFxBaseV5 *fx)
{
    PlayerAtkEventV5 atk_ev;
    MtxFx43 bone_m43;
    MtxFx33 bone_m33;
    s32 finished = AuraFx_TickBaseV5(fx);

    if (!finished && AuraFx_IsActiveV5(fx) && fx->model) {
        PlayerActorV5 *owner;
        AtkEvent_InitV5(&atk_ev);
        owner = BattleActor_FindByIdV5(fx->owner_id);
        if (owner) {
            PlayerModel3DV5 *owner_model = owner->model;
            if (owner_model) {
                VecFx32 hand_shift;
                VecFx32 adj_pos;
                VecFx32 bone_pos;
                Model3D_GetRootMatrixV5(owner_model, FX_V5_BONE_WEAPON_HAND, &bone_m43, &bone_m33);
                vec3_set(&bone_pos, bone_m43.m[3][0], bone_m43.m[3][1], bone_m43.m[3][2]);
                atk_ev.pos = bone_pos;
                if (fx->sub_state) {
                    WeaponFx_GetHandShiftV5(&hand_shift);
                    FxMath_TransformBoneOffsetV5(&adj_pos, &bone_m43, &bone_m33, &hand_shift);
                    atk_ev.pos = adj_pos;
                }
            }
            atk_ev.yaw = owner->yaw;
        }
        atk_ev.atk_type = FX_V5_ATK_TYPE_TECH_BURST;
        AtkEvent_ApplyFxPresetV5(&atk_ev, FX_V5_ATK_TYPE_TECH_BURST);
        AtkEvent_ApplyEffectBankV5(&atk_ev, atk_ev.atk_type);
        atk_ev.owner_id = fx->owner_id;
        AtkEvent_SpawnTechBurstV5(&atk_ev, 0);
    }
    return finished;
}
