// FUN_0207816c - readable. matched: src/arm9/FUN_0207816c.c
/* Advance the quest RNG and return a scaled random value, or 0 if uninitialized. */
#include <psz_quest_data.h>

u32 QuestRng_NextScaled(QuestRng *rng, u32 scale)
{
    if (rng->state)
        return QuestRng_Step(rng->state, scale);
    return 0;
}
