// FUN_02078cb8 - readable. matched: src/arm9/FUN_02078cb8.c
/* Return a pointer to the quest mode record inside the active save profile. */
#include <psz_gameplay_v2.h>

QuestModeRecord *QuestSave_GetModeState(void)
{
    return &Gp2_SaveMgrGetActiveSave(Gp2_SaveMgrGetInstance())->quest_mode;
}
