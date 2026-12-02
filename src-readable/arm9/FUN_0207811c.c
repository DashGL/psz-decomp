// FUN_0207811c - readable. matched: src/arm9/FUN_0207811c.c
/* Destroy a QuestRngHolder's underlying RNG state and clear the global holder pointer. */
#include <psz_gameplay_v3.h>

QuestRngHolder *QuestRng_Dtor(QuestRngHolder *holder)
{
    void *rng_state = holder->rng_state;
    GP3_SAFE_DELETE(rng_state,
                    Gp3_RngDestroyState(rng_state); psz_delete(rng_state),
                    holder->rng_state = 0);
    g_QuestRngHolder = 0;
    return holder;
}
