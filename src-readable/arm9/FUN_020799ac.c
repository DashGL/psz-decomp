// FUN_020799ac - readable. matched: src/arm9/FUN_020799ac.c
/* Allocate and construct a 72-byte QuestZoneObj from its initialization argument. */
#include <psz_gameplay_v4.h>

void *QuestZoneObj_Create(void *init_arg)
{
    void *mem = psz_new(QUEST_ZONE_OBJ_SIZE);

    if (mem)
        mem = Gp4_QuestZoneObjCtor(mem, init_arg);
    return mem;
}
