// FUN_0204f400 - readable. matched: src/arm9/FUN_0204f400.c
/* Invalidate the item or weapon model pool for a Mag/weapon key and create a new Mag holder. */
#include <psz_stage_v4.h>

void *MagMgr_RefreshAndCreateHolder(void *unused_mgr, s32 owner_id, const BattleItemKey4V4 *item_key)
{
    if (BattleItemKey_HasSubCatV4(item_key, PLAYER_ITEM_SUB_MAG)) {
        BattleItemKey4V4 mag_key = *item_key;
        ItemModelPool_InvalidateV4(owner_id, &mag_key);
    } else {
        BattleItemKey4V4 wep_key = *item_key;
        WeaponModelPool_InvalidateV4(owner_id, &wep_key);
    }
    return MagHolder_CreateV4(owner_id, item_key);
}
