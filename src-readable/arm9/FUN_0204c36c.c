// FUN_0204c36c - readable. matched: src/arm9/FUN_0204c36c.c
/* Initialize a weapon/armor model loader request, bind target bone 8 or 5, and prefetch all 7 cached part pointers. */
#include "psz_game_v9.h"

#pragma always_inline on

#ifdef __cplusplus
extern "C" {
#endif

void WeaponLoader_InitAndPrefetch(G9WeaponLoaderInitObj *loader, s32 actor_id, void *key, s32 sub_mode)
{
    loader->tag_byte = G9_LOADER_DEFAULT_TAG;
    G9WeaponInitReq req = g_G9DefaultWeaponReq;
    req.bone_id = ~0u;
    if (sub_mode == 0)
        req.bone_id = G9_AURA_BONE_PRIMARY;
    else if (sub_mode == 1)
        req.bone_id = G9_AURA_BONE_OFFHAND;
    G9WeaponReq_ApplyBase(loader, key, &req);
    loader->sub_mode = sub_mode;
    loader->actor_id = actor_id;
    G9WeaponRec_Copy(loader->saved_key, key);
    loader->field_118 = 0;
    loader->field_11c = 0;
    loader->anim_mode = 1;
    G9ItemKey4 key_copy = loader->item_key;
    if (G9WeaponItem_IsValid(&key_copy, 0)) {
        if (G9ItemKey_HasSubKind(&key_copy, G9_WEAPON_SUB_ALL_EQUIP)) {
            if (G9ArmorArc_IsCached(loader->actor_id, &key_copy)) {
                for (s32 part = 0; part < G9_WEAPON_PART_LOAD_MAX; part++) {
                    u32 handle = G9ArmorArc_GetCachedPart(loader->actor_id, loader->part_idx);
                    s32 slot_idx = loader->part_idx;
                    if (slot_idx < G9_WEAPON_PART_LOAD_MAX)
                        loader->part_ptrs[slot_idx] = G9_AS_VOID_PTR(handle);
                    loader->part_idx = loader->part_idx + 1;
                }
                loader->state = G9_LOADER_STATE_COMMIT;
            }
        } else if (G9WeaponArc_IsCached(loader->actor_id, &key_copy, loader->sub_mode)) {
            for (s32 part = 0; part < G9_WEAPON_PART_LOAD_MAX; part++) {
                void *handle = G9WeaponArc_LoadOffhand(loader->actor_id, loader->part_idx, loader->sub_mode);
                s32 slot_idx = loader->part_idx;
                if (slot_idx < G9_WEAPON_PART_LOAD_MAX)
                    loader->part_ptrs[slot_idx] = handle;
                loader->part_idx = loader->part_idx + 1;
            }
            loader->state = G9_LOADER_STATE_COMMIT;
        }
    }
}

#ifdef __cplusplus
}
#endif
