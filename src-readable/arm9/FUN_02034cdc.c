// FUN_02034cdc - readable. matched: src/arm9/FUN_02034cdc.c
/* Release the land model holder and collider manager attached to a scene collision holder. */
#include <psz_stage_ext.h>

void SceneColHolder_ReleaseAll(SceneColHolder *holder)
{
    if (holder->land_model)
        StageExt_LandModelRelease(holder->land_model);
    if (holder->collider_mgr)
        StageExt_ColliderMgrDtor(holder->collider_mgr);
}
