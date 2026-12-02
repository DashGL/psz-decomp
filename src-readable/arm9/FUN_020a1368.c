// FUN_020a1368 - readable. matched: src/arm9/FUN_020a1368.c
/* Compute the overall item-catalog completion percentage across all 17 categories. */
#include <psz_ui_v2.h>

u32 ItemCatalog_CalcCompletionPct(void *catalog)
{
    u32 grand_total = 0;
    u32 collected = 0;
    s32 cat_idx;

    for (cat_idx = 0; cat_idx < ITEM_CATALOG_CATEGORY_COUNT; cat_idx++) {
        collected += ItemCatalog_CountCategory(catalog, cat_idx + 1);
        grand_total += g_ItemCatalogCategoryTotals[cat_idx];
    }
    if (grand_total == collected)
        return ITEM_CATALOG_COMPLETE_PCT;
    return ITEM_CATALOG_COMPLETE_PCT * collected / grand_total;
}
