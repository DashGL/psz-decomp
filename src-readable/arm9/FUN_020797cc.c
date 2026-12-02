// FUN_020797cc - readable. matched: src/arm9/FUN_020797cc.c
/* Construct a quest resource loader with invalid ID and a dedicated heap allocator of given size. */
#include <psz_gameplay_v4.h>

QuestResLoader *QuestResLoader_Ctor(QuestResLoader *loader, u32 heap_size)
{
    Gp4VtblObj *alloc;

    loader->res_id = QUEST_RES_ID_NONE;
    loader->allocator = 0;
    loader->raw_buf = 0;
    loader->parsed_data = 0;
    loader->load_state = QUEST_RES_STATE_IDLE;
    loader->flags = 0;
    alloc = psz_new(QUEST_RES_ALLOC_SIZE);
    if (alloc)
        alloc = Gp4_HeapAllocCtor(alloc, heap_size);
    loader->allocator = alloc;
    return loader;
}
