// FUN_02046020 - readable. matched: src/arm9/FUN_02046020.c
// Looks up the 3D projectile muzzle offset VecFx32 for ranged weapon categories 8..13 (Handgun..Laser).

#include <psz_effect.h>

extern VecFx32 g_MuzzleHandgun[];
extern VecFx32 g_MuzzleRifle[];
extern VecFx32 g_MuzzleGunblade[];
extern VecFx32 g_MuzzleMechgun[];
extern VecFx32 g_MuzzleBazooka[];
extern VecFx32 g_MuzzleLaser[];

void WeaponIdDB_GetMuzzleOffset(void *ctx, VecFx32 *out, const ItemIdKey *key, int alt_hand) {
    VecFx32 v_handgun;
    VecFx32 v_rifle;
    VecFx32 v_gunblade;
    VecFx32 v_mech_l;
    VecFx32 v_mech_r;
    VecFx32 v_bazooka;
    VecFx32 v_laser;
    VecFx32 zero;
    ItemIdKey query_key;
    ItemIdKey check_key;
    u32 cat;
    u32 tier;
    u32 flat_idx;

    check_key = *key;
    if (Item_IsCategory(&check_key, 0)) {
        cat = key->bytes[1];
        tier = key->bytes[3];
        query_key = *key;
        flat_idx = WeaponIdDB_GetTierFlatIndex(cat, tier, Weapon_GetModelSelector(ctx, &query_key));
        switch (cat) {
        case 8:
            vec3_set(&v_handgun, g_MuzzleHandgun[flat_idx].x, g_MuzzleHandgun[flat_idx].y, g_MuzzleHandgun[flat_idx].z);
            *out = v_handgun;
            break;
        case 9:
            vec3_set(&v_rifle, g_MuzzleRifle[flat_idx].x, g_MuzzleRifle[flat_idx].y, g_MuzzleRifle[flat_idx].z);
            *out = v_rifle;
            break;
        case 10:
            vec3_set(&v_gunblade, g_MuzzleGunblade[flat_idx].x, g_MuzzleGunblade[flat_idx].y, g_MuzzleGunblade[flat_idx].z);
            *out = v_gunblade;
            break;
        case 11:
            if (alt_hand) {
                u32 idx = flat_idx * 2;
                vec3_set(&v_mech_l, g_MuzzleMechgun[idx].x, g_MuzzleMechgun[idx].y, g_MuzzleMechgun[idx].z);
                *out = v_mech_l;
            } else {
                u32 idx = flat_idx * 2 + 1;
                vec3_set(&v_mech_r, g_MuzzleMechgun[idx].x, g_MuzzleMechgun[idx].y, g_MuzzleMechgun[idx].z);
                *out = v_mech_r;
            }
            break;
        case 12:
            vec3_set(&v_bazooka, g_MuzzleBazooka[flat_idx].x, g_MuzzleBazooka[flat_idx].y, g_MuzzleBazooka[flat_idx].z);
            *out = v_bazooka;
            break;
        case 13:
            vec3_set(&v_laser, g_MuzzleLaser[flat_idx].x, g_MuzzleLaser[flat_idx].y, g_MuzzleLaser[flat_idx].z);
            *out = v_laser;
            break;
        }
    } else {
        zero.x = 0;
        zero.y = 0;
        zero.z = 0;
        *out = zero;
    }
}
