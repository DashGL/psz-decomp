// FUN_020b6b78 - readable. matched: src/arm9/FUN_020b6b78.c
/* Map item-drop category IDs (0x13..0x1c) to a category index and extract two drop parameter bytes. */
#include "psz_upper_v7.h"

s32 ItemDrop_DecodeCategory(s32 *out_category, s32 *out_param_a, s32 *out_param_b, s32 category_id)
{
    UpperItemDropRaw14 raw_pair;
    UpperItemDropSlice6 slice;
    s32 matched = 0;
    s32 cat_idx = -1;
    s32 table_idx = -1;
    s32 use_hi_half = 0;
    switch (category_id) {
    case 0x13:
        cat_idx = 0;
        table_idx = 0;
        break;
    case 0x14:
        cat_idx = 0;
        table_idx = 0;
        use_hi_half = 1;
        break;
    case 0x15:
        cat_idx = 1;
        table_idx = 1;
        break;
    case 0x16:
        cat_idx = 1;
        table_idx = 1;
        use_hi_half = 1;
        break;
    case 0x17:
        cat_idx = 2;
        table_idx = 2;
        break;
    case 0x18:
        cat_idx = 2;
        table_idx = 2;
        use_hi_half = 1;
        break;
    case 0x19:
        cat_idx = 3;
        table_idx = 2;
        break;
    case 0x1a:
        cat_idx = 3;
        table_idx = 2;
        use_hi_half = 1;
        break;
    case 0x1b:
        cat_idx = 4;
        table_idx = 3;
        break;
    case 0x1c:
        cat_idx = 4;
        table_idx = 3;
        use_hi_half = 1;
        break;
    case 0x20:
        break;
    }
    if (cat_idx != -1) {
        raw_pair = UPPER7_COPY_B14(ItemDrop_LookupTable(table_idx, 1));
        slice = UPPER7_COPY_B6(raw_pair);
        if (use_hi_half) {
            slice.bytes[0] = raw_pair.bytes[6];
            slice.bytes[1] = raw_pair.bytes[7];
            slice.bytes[2] = raw_pair.bytes[8];
            slice.bytes[3] = raw_pair.bytes[9];
            slice.bytes[4] = raw_pair.bytes[10];
            slice.bytes[5] = raw_pair.bytes[11];
        }
        *out_category = cat_idx;
        *out_param_a = slice.bytes[4];
        *out_param_b = slice.bytes[5];
        matched = 1;
    }
    return matched;
}
