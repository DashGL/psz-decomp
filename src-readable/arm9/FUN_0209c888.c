// FUN_0209c888 - readable. matched: src/arm9/FUN_0209c888.c
/* Validate item_id when the descriptor kind is 1..3 or (5 with sub_kind 0), returning -1 if invalid or fallback_id otherwise. */
#include "psz_game_v8.h"

int ItemDesc_ResolveValidId(void *unused_ctx, int fallback_id, int item_id, const G8ItemDesc *desc)
{
    const G8ItemKindInfo *kind_info = &desc->info;
    int kind = kind_info->kind;
    if (kind == G8_ITEM_DESC_KIND_1 || kind == G8_ITEM_DESC_KIND_2 ||
        kind == G8_ITEM_DESC_KIND_3 || (kind == G8_ITEM_DESC_KIND_5 && !kind_info->sub_kind)) {
        if (!G8ItemId_IsValid(item_id))
            item_id = -1;
        return item_id;
    }
    return fallback_id;
}
