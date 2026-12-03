// FUN_0204f0c4 - readable. matched: src/arm9/FUN_0204f0c4.c
/* Spawn a weapon/charge flash effect for a visible actor in mode 0 (hand bones), mode 1 (ground), or mode 2 (muzzle bone). */
#define G9_USE_ARM_MTX_FULL
#include "psz_game_v9.h"

void WeaponFlash_SpawnEffect(s32 actor_id, G9ItemKey4 *item_key, s32 spawn_mode)
{
    G9FlashEffectDesc desc_a, desc_b, desc_c;
    VecFx32 actor_pos, ground_pos;
    MtxFx43 bone_m43;
    if (!G9Actor_IsVisible(G9_AS_U32(actor_id)))
        return;
    {
        MtxFx33 root_rot;
        MtxFx43 root_m43;
        MtxFx33 bone_rot;
        G9EntityModelOwner *owner = G9_AS_ENTITY_MODEL_OWNER(G9Actor_FindById(G9_AS_U32(actor_id)));
        VecFx32 muzzle_off, world_pos, scale_a, scale_c;
        if (!owner)
            return;
        if (spawn_mode == 0) {
            G9EffectParam_Init(&desc_a);
            desc_a.fx_kind = G9_FLASH_FX_KIND;
            desc_a.sfx_bank = 1;
            desc_a.sfx_id = G9_FLASH_SFX_ID;
            desc_a.sfx_param = -1;
            desc_a.owner_id = actor_id;
            desc_a.bone_id = G9_AURA_BONE_PRIMARY;
            scale_a.x = FX32_HALF;
            scale_a.y = FX32_HALF;
            scale_a.z = FX32_HALF;
            desc_a.scale = scale_a;
            desc_a.flags |= G9_FLASH_FLAG_BIT;
            G9Effect_Spawn(&desc_a, 0, 0);
            if (G9WeaponKey_MatchesKind(item_key, G9_FLASH_OFFHAND_KIND_A)
                || G9WeaponKey_MatchesKind(item_key, G9_FLASH_OFFHAND_KIND_B)) {
                desc_a.bone_id = G9_AURA_BONE_OFFHAND;
                desc_a.sfx_bank = 0;
                desc_a.sfx_id = -1;
                desc_a.sfx_param = -1;
                G9Effect_Spawn(&desc_a, 0, 0);
            }
        } else if (spawn_mode == 1) {
            G9EffectParam_Init(&desc_b);
            desc_b.fx_kind = G9_FLASH_FX_KIND;
            desc_b.owner_id = actor_id;
            actor_pos = owner->pos;
            ground_pos.x = actor_pos.x;
            ground_pos.y = FX32_ONE;
            ground_pos.z = actor_pos.z;
            desc_b.pos = ground_pos;
            desc_b.sfx_id = G9_FLASH_SFX_ID;
            desc_b.sfx_param = -1;
            desc_b.flags |= G9_FLASH_FLAG_BIT;
            desc_b.sfx_bank = 1;
            G9Effect_Spawn(&desc_b, 0, 0);
        } else if (spawn_mode == 2) {
            void *owner_model = owner->model_obj;
            if (owner_model) {
                MTX_Identity43_(&bone_m43);
                MTX_Identity33_(&root_rot);
                G9Model_GetBoneMatrix(owner_model, G9_AS_U32(G9WeaponKey_GetBoneIndex(item_key)), &bone_m43, &bone_rot);
                G9Model_GetBoneMatrix(owner_model, 0, &root_m43, &root_rot);
                G9WeaponKey_GetMuzzleOff(&muzzle_off, item_key->bytes[3]);
                G9Mtx_TransformOffset(&world_pos, &bone_m43, &root_rot, &muzzle_off);
                G9EffectParam_Init(&desc_c);
                desc_c.fx_kind = G9_FLASH_FX_KIND;
                desc_c.owner_id = actor_id;
                desc_c.pos = world_pos;
                desc_c.sfx_bank = 1;
                desc_c.sfx_id = G9_FLASH_SFX_ID;
                desc_c.sfx_param = -1;
                scale_c.x = G9_FLASH_SCALE_MODE2;
                scale_c.y = G9_FLASH_SCALE_MODE2;
                scale_c.z = G9_FLASH_SCALE_MODE2;
                desc_c.scale = scale_c;
                desc_c.flags |= G9_FLASH_FLAG_BIT;
                G9Effect_Spawn(&desc_c, 0, 0);
            }
        }
    }
}
