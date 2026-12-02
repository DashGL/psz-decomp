// FUN_0207981c - readable. matched: src/arm9/FUN_0207981c.c
/* Advance a quest resource loader state machine, starting any queued load request. */
#include <psz_gameplay_v4.h>

void QuestResLoader_Update(QuestResLoader *loader)
{
    switch (loader->load_state) {
    case QUEST_RES_STATE_IDLE:
        break;
    case QUEST_RES_STATE_QUEUED:
        Gp4_QuestResLoaderStart(loader);
        break;
    case QUEST_RES_STATE_LOADING:
        break;
    }
}
