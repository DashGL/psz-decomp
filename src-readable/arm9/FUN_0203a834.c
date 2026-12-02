// FUN_0203a834 - readable. matched: src/arm9/FUN_0203a834.c
/* Release the player actor's attached Mag render handle through the global Mag manager. */
#include <psz_stage_v4.h>

void PlayerActor_ReleaseMagRender(PlayerActorV4 *actor)
{
    void *mag_mgr = MagMgr_GetInstanceV4();
    MagMgr_ReleaseRenderV4(mag_mgr, actor->mag_render);
    actor->mag_render = 0;
}
