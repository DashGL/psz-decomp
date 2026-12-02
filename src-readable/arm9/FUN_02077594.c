// FUN_02077594 - readable. matched: src/arm9/FUN_02077594.c
/* Clear or set bit 0 on a quest portal's target actor flags when action_mode is 0 or 1. */
#include <psz_quest_data.h>

#ifdef __cplusplus
extern "C" {
#endif

void QuestPortal_SetTargetFlag(QuestPortal *portal, u32 action_mode)
{
    if (action_mode <= 1u) {
        QuestPortalTarget *target = portal->target;
        if (target) {
            int should_clear = Quest_IsBoolInt(action_mode == 0u);
            if (should_clear)
                target->flags &= ~QUEST_PORTAL_TARGET_BIT;
            else
                target->flags |= QUEST_PORTAL_TARGET_BIT;
        }
    }
}

#ifdef __cplusplus
}
#endif
