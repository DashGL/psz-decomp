// FUN_02078100 - readable. matched: src/arm9/FUN_02078100.c
/* Construct a QuestRngHolder, register it globally, and allocate its underlying RNG state. */
#include <psz_gameplay_v3.h>

QuestRngHolder *QuestRng_Ctor(QuestRngHolder *holder)
{
    holder->rng_state = 0;
    g_QuestRngHolder = holder;
    holder->rng_state = Gp3_RngAllocState(0, 0);
    return holder;
}
