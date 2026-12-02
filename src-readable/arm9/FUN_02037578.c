// FUN_02037578 - readable. matched: src/arm9/FUN_02037578.c
/* Return the current signed difficulty byte (+0x0d) from the global stage quest context. */
#include <psz_stage_col.h>

s32 StageQuest_GetDifficulty(void)
{
    return g_StageQuestCtx.difficulty;
}
