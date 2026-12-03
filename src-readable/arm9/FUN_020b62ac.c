// FUN_020b62ac - readable. matched: src/arm9/FUN_020b62ac.c
/* Resolve an item's stat or drop value by category, rolling within table limits when randomize is enabled. */
#include "psz_game_v10.h"

int ItemDrop_ResolveValue(G10ItemDropOwner *owner, G10ItemKey *item, int randomize)
{
    int value = 0;

    if (G10_ItemKeyIsValid(item, 0)) {
        int in_low_group = 0;
        int category = item->bytes[1];
        do {
            if (category < 1)
                break;
            if (category > 7)
                break;
            in_low_group = 1;
        } while (0);
        if (in_low_group || G10_NOT_ZERO(!(category < 8 || category > 13))) {
            if (randomize) {
                s16 limits[12];
                G10ItemKey item_copy = *item;
                if (G10_ItemGetRollLimits(owner->drop_table_id, &item_copy, limits)) {
                    int low = limits[0];
                    int span = limits[1] - low;
                    if (span >= 0)
                        value = low + G10_RandRange(span);
                }
            } else {
                G10ItemKey item_copy = *item;
                G10ItemParam *item_info = G10_ItemLookupParam(&item_copy);
                if (item_info)
                    value = item_info->base_val;
            }
        } else if (G10_NOT_ZERO(!(category < 14 || category > 16))) {
            G10ItemKey item_copy = *item;
            G10ItemParam *item_info = G10_ItemLookupParam(&item_copy);
            if (item_info) {
                int kind = item_info->param_kind;
                if (kind == 1)
                    value = G10_ItemGetSpecialValue(kind, item_info->sub_param);
            }
        }
    }
    return value;
}
