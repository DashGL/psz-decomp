// FUN_0204e994 - readable. matched: src/arm9/FUN_0204e994.c
/* Build a default consumable item grant descriptor and copy it to the output record. */
#include <psz_stage_v3.h>

void ItemDesc_BuildGrant(BattleItemGrantV3 *out_grant, u32 item_id, void *extra)
{
    BattleItemGrantV3 grant_buf;
    BattleItemEntry_ClearV3(&grant_buf);
    grant_buf.category = BATTLE_GRANT_CAT_CONSUMABLE;
    grant_buf.subtype = BATTLE_GRANT_SUB_DEFAULT;
    grant_buf.flags = 0;
    grant_buf.item_id = item_id;
    BattleItemGrant_FinishV3(&grant_buf, extra);
    *out_grant = grant_buf;
}
