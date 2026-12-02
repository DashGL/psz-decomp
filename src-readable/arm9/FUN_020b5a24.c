// FUN_020b5a24 - readable. matched: src/arm9/FUN_020b5a24.c
/* Classify an equipment descriptor into type-1, type-2, or other via two category probes. */
#include <psz_engine_v4.h>

s32 EquipSlot_ClassifyDescriptor(void *unused_ctx, void *equip_ctx, void *desc)
{
    s32 category = EQUIP_DESC_CLASS_OTHER;

    if (EquipDesc_TestCategory(equip_ctx, 1, desc))
        category = EQUIP_DESC_CLASS_TYPE1;
    else if (EquipDesc_TestCategory(equip_ctx, 2, desc))
        category = EQUIP_DESC_CLASS_TYPE2;
    return category;
}
