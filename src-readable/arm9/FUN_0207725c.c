// FUN_0207725c - readable. matched: src/arm9/FUN_0207725c.c
/* Classify a quest portal descriptor into warp, direct, area, or demo-area kind. */
#include <psz_quest_data.h>

int QuestPortal_GetKind(QuestPortal *portal)
{
    QuestAreaKeyBuf area_key;

    switch (portal->desc->kind) {
    case 0:
    case 3:
    case 4:
        return QUEST_PORTAL_KIND_WARP;
    case 1:
        return QUEST_PORTAL_KIND_DIRECT;
    case 2:
        AreaManager_CopyCurrentKey(&area_key, g_QuestAreaMgrHandle);
        if (AreaKey_GetDemoCutscene(&area_key, 0))
            return QUEST_PORTAL_KIND_AREA_DEMO;
        return QUEST_PORTAL_KIND_AREA;
    }
    return QUEST_PORTAL_KIND_WARP;
}
