// FUN_02046000 - readable. matched: src/arm9/FUN_02046000.c
// Packs (cat, tier, sub) into a temporary ItemIdKey and queries WeaponIdDB_GetMuzzleOffset.

#include <psz_effect.h>

void WeaponIdDB_GetMuzzleByParts(void *ctx, VecFx32 *out, u32 cat, u32 tier, u32 sub, u32 alt_hand) {
    u8 key_buf[16];
    ItemIdKey *key = (ItemIdKey *)key_buf; /* note: 16B stack pad matches original stack frame (measured) */
    key_buf[0] = 0;
    key_buf[1] = cat;
    key_buf[3] = tier;
    key_buf[2] = sub;
    WeaponIdDB_GetMuzzleOffset(ctx, out, key, alt_hand);
}
