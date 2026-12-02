// FUN_02077114 - readable. matched: src/arm9/FUN_02077114.c
/* Notify the portal menu controller if active, then perform base portal cleanup. */
#include <psz_quest_data.h>

void QuestPortal_OnClose(QuestPortal *portal)
{
    if (portal->active_flag) {
        QuestPortalDesc *desc = portal->desc;
        s32 param_b = desc->menu_param_b;
        void *ctrl = PortalMenu_GetController();
        PortalMenu_NotifyClose(ctrl, desc->menu_param_a, param_b, 2, 0);
    }
    QuestPortal_BaseClose(portal);
}
