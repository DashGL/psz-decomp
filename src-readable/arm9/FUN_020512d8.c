// FUN_020512d8 - readable. matched: src/arm9/FUN_020512d8.c
/* Store the new enemy pool state index and invoke its member handler from the state table. */
#include <psz_gameplay_v2.h>

#ifdef __cplusplus
extern "C" {
#endif

void EnemyPoolMgr_SetState(EnemyPoolStateObj *pool_mgr, u32 next_state)
{
    pool_mgr->state_index = next_state;
    void (EnemyPoolStateObj::*state_fn)() = g_EnemyPoolStateTable[next_state].handler;
    if (state_fn)
        (pool_mgr->*state_fn)();
}

#ifdef __cplusplus
}
#endif
