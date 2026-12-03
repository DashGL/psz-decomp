// FUN_0203d0d0 - readable. matched: src/arm9/FUN_0203d0d0.c
/* Consume a stat material item from inventory, update or reset save material counts, recalc stats, and sync max HP. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 Player_UseMaterialItem(G9PlayerStatActor *actor, G9MaterialDesc *item_desc)
{
    if (G9Inventory_ContainsItem(actor->inventory_ctx, item_desc)) {
        G9SaveStatRecord *stat_rec = G9_SAVE_STAT_RECORD(G9SaveMgr_GetActiveSlot(G9SaveMgr_GetInstance()));
        u32 mat_category = item_desc->category;
        if (G9Item_Consume(item_desc, 1)) {
            u32 prev_max_hp = stat_rec->max_hp;
            if (mat_category == G9_MATERIAL_RESET_CAT) {
                for (s32 slot_idx = 0; slot_idx < G9_MATERIAL_SLOT_COUNT; slot_idx++)
                    stat_rec->material_counts[slot_idx] = 0;
            } else {
                u8 *counts = stat_rec->material_counts;
                counts[mat_category] = G9_AS_U8(counts[mat_category] + 1);
            }
            actor->RecalcStats();
            if (stat_rec->max_hp != prev_max_hp)
                G9Player_SyncMaxHp(actor);
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
