// FUN_0209c314 - readable. matched: src/arm9/FUN_0209c314.c
/* Roll a technique disk level from the player-level range table, clamp to the region cap, and pack it. */
#include <psz_ui_v6.h>

void LootDrop_RollTechDiskLevel(LootTechDiskItem *disk)
{
    s32 region;
    s32 mode;
    s32 band_idx;

    disk->packed_level = (disk->packed_level & TECH_DISK_LEVEL_MASK) | (1u << TECH_DISK_LEVEL_SHIFT);
    if (g_LootOverrideActive)
        region = g_LootOverrideRegion;
    else
        region = g_FieldDifficultyTable[13];
    mode = UIV6_FLAG_BOOL(g_LootOverrideActive && g_LootOverrideMode == TECH_DISK_MODE_ALT_VAL);
    band_idx = (PlayerSession_GetLevel() - 1) / TECH_DISK_LEVEL_BAND_DIV;
    if (UIV6_TO_U32(band_idx) < TECH_DISK_BAND_COUNT) {
        TechDiskRangeByte *range = &g_TechDiskLevelRanges[mode][band_idx];
        s32 min_lv = range->low;
        s32 max_lv = range->high;
        s32 rolled_lv = min_lv + UiV6_LootRollUniform(max_lv - min_lv + 1);
        s32 cap_lv = g_TechDiskRegionCaps[region];

        if (rolled_lv >= cap_lv)
            rolled_lv = cap_lv;
        disk->packed_level = (disk->packed_level & TECH_DISK_LEVEL_MASK) |
            (UIV6_TO_U32(rolled_lv) << TECH_DISK_LEVEL_SHIFT);
    }
}
