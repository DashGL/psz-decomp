// FUN_02099620 - readable. matched: src/arm9/FUN_02099620.c
/* Populate a shop's weapon and armor/unit inventories for a given player level tier from ZARC archive tables. */
#include "psz_game_v10.h"

void ShopStock_LoadForLevel(G10ShopStock *shop, ZARCArchive *archive, int level)
{
    G10ItemKey weapon_key, gear_key;
    int tier, entry_size, grp, slot;

    if (level < G10_SHOP_MIN_LEVEL || level > G10_SHOP_MAX_LEVEL)
        return;
    G10_ShopFreePtr(shop, shop->weapons);
    G10_ShopFreePtr(shop, shop->gear);
    tier = (level - 1) / 5;
    shop->weapons = G10_PoolAllocAligned(shop->allocator, 0x3c, 0x10);
    entry_size = ZARC_GetEntrySize(archive, 2);
    if (entry_size > 0) {
        void *buf = G10_PoolAllocAligned(shop->allocator, entry_size, 0x10);
        G10ShopRow8 *rows;
        ZARC_ReadEntrySync(archive, 2, G10_AS_U8_PTR(buf));
        rows = G10_RelResolveTable(buf);
        for (grp = 0; grp < G10_SHOP_GROUPS; grp++) {
            shop->group_counts[grp] = 1;
            if (rows[grp].data) {
                u8 *vals = rows[grp].data + tier * 8;
                for (slot = 0; slot < G10_SHOP_WEAPONS_PER_GROUP; slot++) {
                    G10_ItemKeyClear(&weapon_key);
                    weapon_key.bytes[0] = 0;
                    weapon_key.bytes[3] = vals[slot * 2];
                    weapon_key.bytes[1] = rows[grp].kinds[slot];
                    weapon_key.bytes[2] = vals[slot * 2 + 1];
                    G10_ItemKeyCopy(&shop->weapons[slot + grp * G10_SHOP_WEAPONS_PER_GROUP], &weapon_key);
                }
                shop->group_counts[grp] = G10_READ_S16_AT(vals, 6);
            }
        }
        G10_PoolFree(shop->allocator, buf);
    }
    shop->gear = G10_PoolAllocAligned(shop->allocator, 0x64, 0x10);
    entry_size = ZARC_GetEntrySize(archive, 1);
    if (entry_size > 0) {
        void *buf = G10_PoolAllocAligned(shop->allocator, entry_size, 0x10);
        G10ShopRow12 *rows;
        ZARC_ReadEntrySync(archive, 1, G10_AS_U8_PTR(buf));
        rows = G10_RelResolveTable(buf);
        for (grp = 0; grp < G10_SHOP_GROUPS; grp++) {
            if (rows[grp].data) {
                u8 *vals = rows[grp].data + tier * 10;
                for (slot = 0; slot < G10_SHOP_ARMOR_PER_GROUP; slot++) {
                    G10_ItemKeyClear(&gear_key);
                    if (!slot)
                        gear_key.bytes[0] = 1;
                    else
                        gear_key.bytes[0] = 2;
                    gear_key.bytes[3] = vals[slot * 2];
                    gear_key.bytes[1] = rows[grp].kinds[slot];
                    gear_key.bytes[2] = vals[slot * 2 + 1];
                    G10_ItemKeyCopy(&shop->gear[slot + grp * G10_SHOP_ARMOR_PER_GROUP], &gear_key);
                }
            }
        }
        G10_PoolFree(shop->allocator, buf);
    }
}
