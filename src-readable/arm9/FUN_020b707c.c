// FUN_020b707c - readable. matched: src/arm9/FUN_020b707c.c
/* Check whether the character satisfies level, race/class cap, and stat cost for a technique disk. */
#include <psz_engine_v5.h>

s32 TechDisk_CanLearn(CharEquipCtx *ctx, EquipWeaponDesc *disk_item)
{
    s32 tech_type = disk_item->tech_or_mat_id;
    s32 disk_level = ENG5_TECH_DISK_LEVEL(disk_item->attr_word);
    TechTableEntry entry = *TechDb_GetEntry(tech_type, disk_level);

    if (tech_type >= 0 && tech_type <= TECH_TYPE_MAX &&
        disk_level >= 0 && disk_level <= TECH_LEVEL_MAX) {
        s32 max_level = TechDb_GetMaxLevel(tech_type, ctx->race_id, ctx->class_id);
        s32 req_stat = entry.required_stat;

        if (disk_level <= max_level &&
            ctx->stats.tech_levels[tech_type] < disk_level &&
            ctx->stats.char_level >= req_stat)
            return 1;
    }
    return 0;
}
