// FUN_020ae5d8 - readable. matched: src/arm9/FUN_020ae5d8.c
/* Classify an item identifier, kind, and flag into a catalog category index and fetch its localized label. */
#include <psz_ui_v5.h>

u32 ItemCatalog_GetCategoryLabel(s32 item_id, s32 item_kind, s32 alt_flag)
{
    s32 item_group;

    if (item_id == 0x4e85 || (item_id >= 0x59d8 && item_id <= 0x5dbf))
        item_group = 1;
    else if (item_id == 0x4e8c)
        item_group = 2;
    else if (item_id == 0x4e8e)
        item_group = 3;
    else if (item_id >= 0xc800 && item_id <= 0xc863)
        item_group = 4;
    else if (item_id >= 0xc350 && item_id <= 0xc3b3)
        item_group = 5;
    else if (item_id == 0xc79f)
        item_group = 7;
    else if ((item_id >= 0xc738 && item_id <= 0xc79b) || (item_id >= 0xc79c && item_id <= 0xc7ff) || (item_id >= 0xc864 && item_id <= 0xc8c7))
        item_group = 6;
    else if ((item_id >= 0xcb20 && item_id <= 0xcb23) || (item_id >= 0xcb84 && item_id <= 0xcb87) || (item_id >= 0xcbe8 && item_id <= 0xcbeb))
        item_group = 8;
    else if (item_id == 0x13a2e)
        item_group = 9;
    else if ((item_id >= 0x4e20 && item_id <= 0x5207) || (item_id >= 0xcb20 && item_id <= 0xcb83) ||
             (item_id >= 0xcb84 && item_id <= 0xcbe7) || (item_id >= 0xcbe8 && item_id <= 0xcc4b) ||
             (item_id >= 0xcc4c && item_id <= 0xccaf) || (item_id >= 0xcf08 && item_id <= 0xcf6b) ||
             (item_id >= 0xcf6c && item_id <= 0xcfcf) || (item_id >= 0xcfd0 && item_id <= 0xd033))
        item_group = 0;
    else if (item_kind == 7)
        item_group = 13;
    else if (alt_flag)
        item_group = 10;
    else if (item_id < 0x7918 || item_id > 0x7cff)
        item_group = 11;
    else
        item_group = 12;
    return TextTable_GetEntry(0, ITEM_CAT_TEXT_TABLE_ID, item_group);
}
