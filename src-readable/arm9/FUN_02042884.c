// FUN_02042884 - readable. matched: src/arm9/FUN_02042884.c
/* Shut down the enemy pool and stage sub-manager singletons in reverse init order. */
#include <psz_model3d.h>

void StageEventMgr_ShutdownSubs(void)
{
    EnemyPoolMgr_Shutdown(g_EnemyPoolMgr);
    StageSubMgr_Shutdown(g_StageSubMgr);
}
