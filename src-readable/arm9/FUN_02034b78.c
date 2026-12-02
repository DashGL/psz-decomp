// FUN_02034b78 - readable. matched: src/arm9/FUN_02034b78.c
/* Return the active collider manager from the global scene collision holder, or NULL. */
#include <psz_stage_ext.h>

void *SceneColMgr_GetColliderMgr(void)
{
    SceneColHolder *holder = g_SceneColMgr;
    if (holder)
        return holder->collider_mgr;
    return 0;
}
