// FUN_0209afe0 - readable. matched: src/arm9/FUN_0209afe0.c
/* Materialize a raw loot descriptor into either a clamped Meseta drop or a single item with extra modifiers. */
#include <psz_ui_v5.h>

void LootDrop_MaterializeItem(const LootRawDesc *raw_desc, LootItemOut *out_item, s32 extra_mod)
{
    if (raw_desc->item_kind == LOOT_ITEM_KIND_MESETA) {
        s32 meseta = raw_desc->amount_or_id;
        if (meseta > LOOT_MESETA_MAX)
            meseta = LOOT_MESETA_MAX;
        ItemDesc_Reset(out_item);
        out_item->item_kind = LOOT_ITEM_KIND_MESETA;
        ItemDesc_SetCountOrMeseta(out_item, meseta);
    } else {
        ItemDesc_Reset(out_item);
        ItemDesc_CopyFromRaw(out_item, raw_desc);
        ItemDesc_SetCountOrMeseta(out_item, 1);
        ItemDesc_ApplyExtraMod(out_item, extra_mod);
    }
}
