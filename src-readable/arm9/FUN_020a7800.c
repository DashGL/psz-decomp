// FUN_020a7800 - readable. matched: src/arm9/FUN_020a7800.c
/* Initialize a mag item record with bounded type and attribute bucket, then roll attributes. */
#include <psz_ui_v2.h>

s32 MagItem_InitDefault(MagItemRecord *mag_item, s32 mag_type, s32 attr_bucket)
{
    BattleItemEntry_Clear(mag_item);
    mag_item->category = MAG_ITEM_CATEGORY;
    mag_item->subtype = MAG_ITEM_SUBTYPE;
    if (mag_type >= 0 && mag_type < MAG_TYPE_MAX_COUNT)
        mag_item->mag_type = mag_type;
    else
        mag_item->mag_type = 0;
    if (attr_bucket < 0 || attr_bucket >= MAG_ATTR_BUCKET_COUNT)
        mag_item->attr_bucket = StageRng_RandRange(MAG_ATTR_BUCKET_COUNT);
    else
        mag_item->attr_bucket = attr_bucket;
    ItemDrop_RollElementAttr(mag_item);
    return 1;
}
