// FUN_02079834 - readable. matched: src/arm9/FUN_02079834.c
/* Request loading a quest resource ID synchronously or asynchronously, reloading if forced. */
#include <psz_gameplay_v4.h>

void QuestResLoader_RequestLoad(QuestResLoader *loader, s32 target_id, s32 async_mode, s32 force_reload)
{
    if (loader->res_id != target_id || force_reload) {
        QuestResLoader_Unload(loader);
        loader->res_id = target_id;
        if (async_mode)
            loader->flags |= QUEST_RES_FLAG_ASYNC;
        else
            loader->flags &= ~QUEST_RES_FLAG_ASYNC;
        if (async_mode)
            loader->load_state = QUEST_RES_STATE_QUEUED;
        else
            Gp4_QuestResLoaderStart(loader);
    }
}
