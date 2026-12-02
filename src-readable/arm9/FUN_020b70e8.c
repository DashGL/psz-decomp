// FUN_020b70e8 - readable. matched: src/arm9/FUN_020b70e8.c
/* Check whether a stat material (or reset material) can be consumed under the class limit. */
#include <psz_engine_v5.h>

s32 Material_CanUse(CharMaterialCtx *ctx, EquipWeaponDesc *mat_item)
{
    s32 mat_category = mat_item->tech_or_mat_id;
    s32 used_total = 0;
    s32 mat_idx;
    ClassMaterialLimits limits;

    for (mat_idx = 0; mat_idx < MATERIAL_CATEGORY_COUNT; mat_idx++)
        used_total += ctx->used_materials[mat_idx];
    if (mat_category == MATERIAL_CATEGORY_RESET) {
        if (used_total > 0)
            return 1;
    } else if (mat_category >= 0 && mat_category < MATERIAL_CATEGORY_COUNT) {
        if (CharStats_GetMaterialLimits(&limits) == 1 && used_total < limits.max_total)
            return 1;
    }
    return 0;
}
