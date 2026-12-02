// FUN_02045bd8 - readable. matched: src/arm9/FUN_02045bd8.c
// Bump-allocates a Mag or Weapon sub-asset from its per-player scratch pool and starts ZARC_ReadEntryAsync on item/weapon.zarc.

#include <psz_effect.h>

extern "C" {
extern WeaponZarcManager g_EffectArchiveBank;
extern char *g_ItemPoolResPtrs[][EFFECT_RES_SLOT_COUNT];
extern char *g_ItemPoolCursors[];
extern char *g_ItemPoolBases[];
extern char *g_WeaponPoolResPtrs[][EFFECT_RES_SLOT_COUNT][2];
extern char *g_WeaponPoolCursors[];
extern char *g_WeaponPoolBases[];

void *WeaponZarc_LoadAssetAsync(int owner, ItemIdKey *key, int res_slot, int hand, int selector, u32 async_arg, u32 async_tag) {
    char *result = 0;
    int zarc_idx = WeaponZarc_ResolveEntryIndex(key, res_slot, hand, selector);
    if (zarc_idx >= 0) {
        WeaponArchive_Acquire();
        if (g_EffectArchiveBank.weapon_zarc && zarc_idx >= 0) {
            s32 size = ZARC_GetEntrySize(g_EffectArchiveBank.weapon_zarc, zarc_idx);
            if (size > 0) {
                if (ItemSlot_IsValid(owner) && Item_IsCategory(key, 0)) {
                    if (Item_IsSubCategory(key, 17)) {
                        char *&slot_ref = g_ItemPoolResPtrs[owner][res_slot];
                        result = slot_ref;
                        if (!result) {
                            char *&cursor = g_ItemPoolCursors[owner];
                            result = cursor;
                            if (result) {
                                char *next = result + size;
                                int used;
                                cursor = next;
                                used = next - g_ItemPoolBases[owner];
                                if (g_EffectArchiveBank.item_pool_max < used)
                                    g_EffectArchiveBank.item_pool_max = used;
                            }
                        }
                        slot_ref = result;
                    } else {
                        char *&slot_ref = g_WeaponPoolResPtrs[owner][res_slot][hand];
                        result = slot_ref;
                        if (!result) {
                            char *&cursor = g_WeaponPoolCursors[owner];
                            result = cursor;
                            if (result) {
                                char *next = result + size;
                                int used;
                                cursor = next;
                                used = next - g_WeaponPoolBases[owner];
                                if (g_EffectArchiveBank.weapon_pool_max < used)
                                    g_EffectArchiveBank.weapon_pool_max = used;
                            }
                        }
                        slot_ref = result;
                    }
                } else
                    result = AllocWeaponAssetBuf(size);
                if (result) {
                    g_EffectArchiveBank.async_tag = async_tag;
                    ZARC_ReadEntryAsync(g_EffectArchiveBank.weapon_zarc, zarc_idx, result, async_arg);
                }
            }
        }
    }
    return result;
}
}
