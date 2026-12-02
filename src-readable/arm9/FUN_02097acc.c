// FUN_02097acc - readable. matched: src/arm9/FUN_02097acc.c
/* Query the NPC's equipped weapon statistics and update its scaled attack range threshold. */
#include <psz_ui_v4.h>

s32 NpcActionCtrl_RefreshWeaponRange(NpcActionCtrl *ctrl)
{
    u32 weapon_desc[4];
    NpcWeaponStats weapon_stats;

    NpcDataTable_GetWeaponDesc(NpcDataTable_GetInstance(), weapon_desc, ctrl->slot_id, ctrl->weapon_id);
    if (NpcWeapon_QueryStats(ctrl->owner_ref->actor_id, weapon_desc, &weapon_stats)) {
        ctrl->attack_range = weapon_stats.range_units << NPC_RANGE_SHIFT;
        return 1;
    }
    return 0;
}
