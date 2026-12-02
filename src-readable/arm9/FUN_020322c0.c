// FUN_020322c0 - readable. matched: src/arm9/FUN_020322c0.c
/* Return the slot-1 quest's enemy level scale factor, defaulting to 100. */
#include <psz_scene.h>

u32 QuestManager_GetLevelScale(QuestManager *mgr)
{
    QuestProgressRecord *prog = QuestManager_GetSlot1Progress(mgr);

    if (prog)
        return prog->enemy_level_scale;
    return QUEST_DEFAULT_LEVEL_SCALE;
}
