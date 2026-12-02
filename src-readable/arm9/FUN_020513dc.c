// FUN_020513dc - readable. matched: src/arm9/FUN_020513dc.c
/* Return 1 when the EnemyPoolMgr active encounter lock flag is set. */
#include <psz_combat.h>

s32 EnemyPoolMgr_IsLocked(EnemyPoolMgr *pool_mgr)
{
    if (pool_mgr->locked)
        return 1;
    return 0;
}
