// FUN_02077664 - readable. matched: src/arm9/FUN_02077664.c
/* Return 1 if the quest portal descriptor kind is one of the special kinds (8..10). */
#include <psz_quest_data.h>

int QuestPortal_IsSpecialKind(QuestPortal *portal)
{
    QuestPortalDesc *desc = portal->desc;

    switch (desc->kind) {
    case 8:
    case 9:
    case 10:
        return 1;
    default:
        return 0;
    }
}
