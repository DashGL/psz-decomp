// FUN_020462f0 - readable. matched: src/arm9/FUN_020462f0.c
// Packs (cat, tier, sub) into a temporary ItemIdKey and queries WeaponIdDB_GetBulletEffectId.

#include <psz_effect.h>

u32 WeaponIdDB_GetBulletByParts(void *ctx, u32 cat, u32 tier, u32 sub) {
    u8 key_buf[16];
    ItemIdKey *key = (ItemIdKey *)key_buf; /* note: 16B stack pad matches original stack frame (measured) */
    key_buf[0] = 0;
    key_buf[1] = cat;
    key_buf[3] = tier;
    key_buf[2] = sub;
    return WeaponIdDB_GetBulletEffectId(ctx, key);
}
