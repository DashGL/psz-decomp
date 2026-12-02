// FUN_020b6088 - readable. matched: src/arm9/FUN_020b6088.c
/* Copy the equipped secondary inventory descriptor when present and non-empty. */
#include <psz_engine_v5.h>

s32 EquipSlot_CopySecondaryItem(void *unused_ctx, EquipItemRecord *out_desc)
{
    EquipItemRaw selected = *GlobalEquip_GetSecondaryPtr(GlobalEquip_GetState());

    if (EquipItem_IsEmpty(&selected))
        return 0;
    ENG5_COPY_ITEM_DESC(out_desc, &selected);
    return 1;
}
