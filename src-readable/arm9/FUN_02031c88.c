// FUN_02031c88 - readable. matched: src/arm9/FUN_02031c88.c
/* Return the QuestProgressRecord from mission slot 1, or 0 if unallocated. */
#include <psz_scene.h>

QuestProgressRecord *QuestManager_GetSlot1Progress(QuestManager *mgr)
{
    QuestSlot *slot = mgr->slots[1];

    if (slot)
        return slot->progress;
    return 0;
}
