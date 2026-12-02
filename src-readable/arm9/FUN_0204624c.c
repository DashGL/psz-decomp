// FUN_0204624c - readable. matched: src/arm9/FUN_0204624c.c
// Looks up the 3D offset VecFx32 for Slicer weapons (category 16), or returns zero.

#include <psz_effect.h>

extern const VecFx32 g_SlicerOffsets[];

void WeaponIdDB_GetSlicerOffset(void *ctx, VecFx32 *out, const ItemIdKey *key) {
    if (Item_IsCategory(key, 0) && Item_IsSubCategory(key, 16)) {
        u32 tier = key->bytes[3];
        u32 flat_idx;
        VecFx32 offset;
        int selector = Weapon_GetModelSelector(ctx, key);
        flat_idx = WeaponIdDB_GetTierFlatIndex(16, tier, selector);
        vec3_set(&offset, g_SlicerOffsets[flat_idx].x, g_SlicerOffsets[flat_idx].y, g_SlicerOffsets[flat_idx].z);
        *out = offset;
    } else {
        VecFx32 zero;
        zero.x = 0;
        zero.y = 0;
        zero.z = 0;
        *out = zero;
    }
}
