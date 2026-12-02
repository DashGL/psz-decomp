// FUN_020783b0 - readable. matched: src/arm9/FUN_020783b0.c
/* Reset the quest mode record flags, quest ID, and stage/area slots, returning self. */
#include <psz_gameplay_v2.h>

QuestModeRecord *QuestModeState_Reset(QuestModeRecord *mode_rec)
{
    mode_rec->flags = 0;
    mode_rec->quest_id = QUEST_MODE_ID_NONE;
    mode_rec->stage_slot = 0;
    mode_rec->area_slot = 0;
    return mode_rec;
}
