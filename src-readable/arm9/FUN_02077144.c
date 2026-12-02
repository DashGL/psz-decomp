// FUN_02077144 - readable. matched: src/arm9/FUN_02077144.c
/* Return 1 if the quest portal can currently be activated, 0 otherwise. */
#include <psz_quest_data.h>

int QuestPortal_CanActivate(QuestPortal *portal, int blocked)
{
    int portal_kind;
    int slot_idx;

    if (!blocked) {
        portal_kind = QuestPortal_GetKind(portal);
        if (portal_kind == QUEST_PORTAL_KIND_WARP) {
            slot_idx = 0;
            if (QuestPortal_GetSlotIndex(portal, &slot_idx) &&
                slot_idx == g_QuestModeStateUnk.area_slot &&
                QuestSession_CanTriggerPortal(0))
                return 1;
            return 0;
        }
        if (QuestPortal_IsAreaGated(portal_kind) && !AreaManager_CanLeave(g_QuestAreaMgrPtr))
            return 0;
        if (!portal->target)
            return 1;
        return QuestPortal_TargetReadyInt(portal->target);
    }
    return 0;
}
