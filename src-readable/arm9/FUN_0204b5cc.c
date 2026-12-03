// FUN_0204b5cc - readable. matched: src/arm9/FUN_0204b5cc.c
/* Step the asynchronous weapon/item model part loader FSM through queueing, loading up to 7 parts, offhand bind, and commit. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 WeaponLoaderFsm_Step(G9WeaponLoaderFsm *loader)
{
    s32 step_result = 0, sub_mode, selection;
    void *part_ptr;
    G9ItemKey4 key_b, key_c, key_d, key_a;
    switch (loader->state) {
    case 0:
        loader->state = 1;
    case 1:
        if (WeaponArchive_GetRefCount() > 1)
            break;
        sub_mode = 0;
        key_a = loader->item_key;
        if (G9WeaponItem_IsValid(&key_a, 0))
            sub_mode = loader->sub_mode;
        selection = -1;
        if (!G9WeaponLoader_SelectPart(loader, &selection))
            break;
        key_b = loader->item_key;
        part_ptr = G9WeaponArc_LoadPartAsync(loader->actor_id, &key_b, loader->part_idx, sub_mode,
                                             selection, G9WeaponLoader_OnPartLoaded, loader);
        if (loader->part_idx < G9_WEAPON_PART_LOAD_MAX)
            loader->part_ptrs[loader->part_idx] = part_ptr;
        loader->state = 2;
    case 2:
        if (loader->part_ptrs[loader->part_idx])
            break;
        loader->part_idx++;
        if (loader->part_idx < G9_WEAPON_PART_LOAD_MAX) {
            loader->state = 1;
            step_result = loader->StepLoadQueue();
            if (step_result)
                loader->state = 5;
        } else
            loader->state = 3;
        break;
    case 3:
        key_c = loader->item_key;
        if (G9WeaponItem_IsValid(&key_c, 0)) {
            key_d = loader->item_key;
            if (G9ItemKey_HasSubKind(&key_d, G9_WEAPON_SUB_ALL_EQUIP))
                step_result = 1;
            else {
                s32 mode = loader->sub_mode;
                if (loader->part_ptrs[0] && mode == 1) {
                    part_ptr = G9WeaponArc_LoadOffhand(loader->actor_id, 1, 0);
                    if (!part_ptr)
                        return 0;
                    loader->part_ptrs[1] = part_ptr;
                }
            }
        }
        G9WeaponModel_CommitParts(loader->commit_dst, loader->part_ptrs, step_result);
        loader->ready_state = 2;
        loader->OnPartsCommitted();
        loader->state = 4;
    case 4:
        step_result = G9WeaponLoader_Finish(loader);
        break;
    case 5:
        break;
    }
    return step_result;
}

#ifdef __cplusplus
}
#endif
