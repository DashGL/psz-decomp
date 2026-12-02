// FUN_02078158 - readable. matched: src/arm9/FUN_02078158.c
/* Generate a 16-bit random seed from the 64-bit platform seed generator. */
#include <psz_quest_data.h>

u16 QuestRng_NextSeed16(void)
{
    return QuestRng_Low16(PSZ_GenerateRandomSeed64());
}
