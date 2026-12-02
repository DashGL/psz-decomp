// FUN_02078148 - readable. matched: src/arm9/FUN_02078148.c
/* Seed the quest PRNG64 state with the supplied 32-bit seed when the RNG holder is initialized. */
#include <psz_gameplay_v2.h>

void QuestRng_Seed(QuestRngHolder *holder, u32 seed_val)
{
    if (holder->rng_state)
        Gp2_Prng64Init(holder->rng_state, seed_val, 0);
}
