// FUN_0208b8cc - readable. matched: src/arm9/FUN_0208b8cc.c
/* Check whether a consumable item may be used in the current field/battle state by the active player. */
#include <psz_net_ext.h>

extern void *g_ActivePlayer;
extern StageAreaMgr *g_WorldAreaMgr;

s32 ItemEquip_CanUseInField(void *equip_ctx, ItemEntryHeader *item_entry)
{
    if (g_ActivePlayer && BattlePartyActor_IsDead(g_ActivePlayer))
        return 0;
    if (!ItemEquip_IsAllowedForActor(equip_ctx, item_entry))
        return 0;
    if (BattleItemKey_HasCategory(item_entry, ITEM_CAT_CONSUMABLE)) {
        switch (item_entry->sub_kind) {
        case 3:
        case 6:
            return 0;
        case 0:
            if (ItemEntry_HasSubType(item_entry, ITEM_SUBTYPE_PORTAL_KEY))
                return StageArea_CanUsePortalItem(g_WorldAreaMgr);
            break;
        }
        if (g_ActivePlayer)
            return BattlePlayer_CanUseItem(g_ActivePlayer, item_entry, 1);
        return 1;
    }
    return 0;
}
