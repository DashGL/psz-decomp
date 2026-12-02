// FUN_02079970 - readable. matched: src/arm9/FUN_02079970.c
/* Cancel any in-flight async load, reset resource state, and free the loaded raw buffer. */
#include <psz_gameplay_v4.h>

void QuestResLoader_Unload(QuestResLoader *loader)
{
    loader->parsed_data = 0;
    if (loader->load_state == QUEST_RES_STATE_LOADING)
        Gp4_ResCancelAsync(loader);
    loader->load_state = QUEST_RES_STATE_IDLE;
    loader->res_id = QUEST_RES_ID_NONE;
    if (loader->allocator && loader->raw_buf) {
        Gp4_HeapFreeBlock(loader->allocator, loader->raw_buf);
        loader->raw_buf = 0;
    }
}
