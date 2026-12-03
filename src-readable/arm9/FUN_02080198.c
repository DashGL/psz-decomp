// FUN_02080198 - readable. matched: src/arm9/FUN_02080198.c
/* Sync a special weapon-bone effect (bones 14..17) to its muzzle position and optionally fire a projectile along its forward axis. */
#define G9_SELF_02080198
#define G9_USE_ARM_ATAN2
#define G9_IMPORT_W1_W4_CALLS
#include "psz_game_v9.h"

void Effect_SyncSpecialWeaponBone(G9WeaponBoneAttachFx *fx, void *model)
{
    MtxFx43 bone_m43;
    MtxFx33 bone_m33;
    VecFx32 tip_offset, world_pos, fwd_axis;
    s32 should_spawn = 0, bone_idx, sub_arg, extra_param, duration;
    u16 fire_yaw;
    void *actor;
    if (fx->bone_code == G9_SPECIAL_BONE_SPAWN_A || fx->bone_code == G9_SPECIAL_BONE_SPAWN_B) {
        should_spawn = 1;
        fx->bone_code--;
    }
    bone_idx = (fx->bone_code == G9_SPECIAL_BONE_OFFHAND) ? G9_AURA_BONE_OFFHAND : G9_AURA_BONE_PRIMARY;
    if (!G9Model_GetBoneMatrix(model, G9_AS_U32(bone_idx), &bone_m43, &bone_m33))
        return;
    G9WeaponAtk_GetTipOffset(fx->owner_id, &tip_offset, fx->weapon_cat, fx->weapon_sub, fx->shot_idx,
                             bone_idx == G9_AURA_BONE_OFFHAND);
    G9Mtx_TransformOffset(&world_pos, &bone_m43, &bone_m33, &tip_offset);
    fx->pos = world_pos;
    if (G9_ENUM_BOOL(fx->attach_flags & G9_BONE_FX_FLAG_COPY_ROT)) {
        if (fx->alt_rot_bone != -1)
            G9Model_GetBoneMatrix(model, G9_AS_U32(fx->alt_rot_bone), &bone_m43, &bone_m33);
        fx->orient_mtx = bone_m33;
    }
    if (should_spawn) {
        fwd_axis.x = FX32_ONE;
        fwd_axis.y = 0;
        fwd_axis.z = 0;
        G9Mtx_TransformOffset(&world_pos, &bone_m43, &bone_m33, &fwd_axis);
        fire_yaw = G9Math_Atan2(world_pos.x - bone_m43.m[3][0], world_pos.z - bone_m43.m[3][2]);
        sub_arg = G9WeaponAtk_GetSubArg(fx->owner_id, fx->weapon_cat, fx->weapon_sub, fx->shot_idx);
        extra_param = G9WeaponAtk_GetExtraParam(fx->owner_id);
        duration = 0;
        actor = G9Actor_FindById(G9_AS_U32(fx->owner_id));
        if (actor)
            duration = G9PaTable_GetEntry(fx->weapon_cat, G9Player_GetActivePaId(actor))[5] << 9;
        if (fx->weapon_cat == G9_SPECIAL_CAT_HALF_DUR
            && !G9Actor_IsLocalPlayer(G9_AS_U32(fx->owner_id))
            && !G9Actor_IsAllyNpc(G9_AS_U32(fx->owner_id)))
            duration /= 2;
        Effect_SpawnTechProjectile(fx->weapon_cat, &fx->pos, fire_yaw, fx->owner_id, sub_arg, extra_param, duration, 0);
        G9WeaponAtk_ConsumeShot(fx->owner_id);
    }
}
