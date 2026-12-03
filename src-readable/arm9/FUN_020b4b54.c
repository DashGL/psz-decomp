// FUN_020b4b54 - readable. matched: src/arm9/FUN_020b4b54.c
/* Build a ranged weapon projectile descriptor (categories 8..13) and spawn projectile objects for each target slot. */
#include "psz_game_v10.h"

void CombatRanged_SpawnProjectiles(void *caller, int owner_id, G10ItemKey *item_key, u32 mode, int scale, int target_count, int *target_indices, int *target_values, int first_arg, int second_arg)
{
    G10ProjectileDesc desc;
    VecFx32 muzzle_pos, alt_pos;
    u8 roll_limits[24];
    G10ItemKey key1, key2, key3, key4;
    int idx;
    int category = item_key->bytes[1];
    int in_ranged = (category >= 8 && category <= 13);

    if (G10_IS_ZERO(in_ranged))
        return;
    G10_ProjDescInit(&desc);
    desc.owner_id = owner_id;
    G10_ActorGetMuzzlePos(owner_id, &muzzle_pos, item_key, 0);
    desc.pos = muzzle_pos;
    desc.origin_joint = 8;
    if (mode == 4)
        return;
    switch (mode) {
    default:
    case 0:
        desc.mode_id = 1;
        break;
    case 1:
        desc.mode_id = 2;
        break;
    case 2:
        desc.mode_id = 3;
        break;
    case 5:
        desc.mode_id = 4;
        break;
    case 6:
        desc.mode_id = 5;
        break;
    case 7:
        desc.mode_id = 6;
        break;
    case 3:
        desc.mode_id = 16;
        break;
    case 8:
        desc.mode_id = 17;
        break;
    }
    key1 = *item_key;
    if (G10_ItemHasCategoryFlag(&key1, 12))
        desc.proj_kind = 51;
    else {
        key2 = *item_key;
        if (G10_ItemHasCategoryFlag(&key2, 13))
            desc.proj_kind = 145;
        else
            desc.proj_kind = 49;
    }
    {
        int stat_val = G10_ActorGetAttackStat(owner_id);
        desc.first_arg = first_arg;
        desc.second_arg = second_arg;
        desc.owner_stat = stat_val;
        desc.flags |= (2u << 26);
    }
    for (idx = 0; idx < target_count; idx++) {
        key3 = *item_key;
        if (G10_ItemHasCategoryFlag(&key3, 11)) {
            if (!idx)
                desc.origin_joint = 8;
            else {
                desc.origin_joint = 5;
                G10_ActorGetMuzzlePos(owner_id, &alt_pos, item_key, 1);
                desc.pos = alt_pos;
            }
        }
        if (target_indices[idx] >= 0) {
            int proj_arg = G10_ActorGetProjParam(owner_id, item_key);
            G10ProjectileObj *proj;
            int tgt_idx = target_indices[idx];
            int tgt_val = target_values[idx];
            if (tgt_val)
                tgt_val = target_values[idx];
            desc.target_val = tgt_val;
            desc.target_idx = tgt_idx;
            desc.scale = scale;
            proj = G10_ProjSpawnObject(&desc, item_key->bytes[1], proj_arg);
            if (proj) {
                int has_limits = 0;
                if (proj) {
                    key4 = *item_key;
                    if (G10_ItemGetRollLimits(owner_id, &key4, roll_limits))
                        has_limits = 1;
                }
                if (has_limits) {
                    int val_a = roll_limits[8] << 9;
                    int val_b = roll_limits[9];
                    proj->hit_val_b = val_b;
                    proj->hit_val_a = val_a;
                }
            }
        }
    }
}
