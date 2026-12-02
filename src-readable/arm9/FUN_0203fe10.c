// FUN_0203fe10 - readable. matched: src/arm9/FUN_0203fe10.c
/* Unregister all 7 3D resource groups and sub-resources of an EnemyResourceSlot,
 * delete its NARCArchive, and clear any matching pending async load. */
#include <psz_enemy.h>

#ifdef __cplusplus
struct NarcVirtualObj {
    virtual ~NarcVirtualObj();
};
#endif

extern "C" {
extern void *DAT_02108c84;
extern void FUN_02037b88(void *, u32);
extern void FUN_02037c5c(void *, u32);
extern void FUN_02037d20(void *, u32);
extern void FUN_02045f84(EnemySubResource *);
}

extern "C" void EnemyResourceSlot_Release(EnemyResourceCache *cache, EnemyResourceSlot *slot)
{
    if (!slot->active)
        return;
    EnemyAssetHeader *header = slot->header;
    if (header) {
        void *res_mgr = DAT_02108c84;
        int group = 0;
        EnemyResHandle **group_slots = slot->group_handles; /* note: keeps slot+0x14 base in r7 after group=0 (measured) */
        for (; group < ENEMY_RES_GROUP_COUNT; group++) {
            int count = header->groups[group].count;
            for (int i = 0; i < count; i++) {
                EnemyResHandle *elem = &group_slots[group][i];
                if (!group)
                    FUN_02037b88(res_mgr, elem->res_id);
                else if (group == 1)
                    FUN_02037c5c(res_mgr, elem->res_id);
                else
                    FUN_02037d20(res_mgr, elem->res_id);
            }
            EnemyResHandle *handles = group_slots[group];
            if (handles) {
                psz_delete_buf(handles);
                group_slots[group] = 0;
            }
        }
        if (slot->sub_resources) {
            for (int i = 0; i < header->sub_count; i++) {
                EnemySubResource *sub = &slot->sub_resources[i];
                if (sub->has_shared_tex)
                    sub->handles[1] = RES_HANDLE_INVALID;
                FUN_02045f84(&slot->sub_resources[i]);
            }
            psz_delete_buf(slot->sub_resources);
        }
    }
    NarcVirtualObj *narc = (NarcVirtualObj *)slot->narc;
    if (narc) {
        delete narc;
        slot->narc = 0;
    }
    EnemyResourceSlot_Reset(slot);
    int current = cache->loading_slot;
    int slot_idx = (int)((const u8 *)slot - (const u8 *)cache->slots) / (int)sizeof(EnemyResourceSlot);
    if (current == slot_idx) {
        cache->pending_ids[current] = -1;
        cache->loading_slot = -1;
    }
}
