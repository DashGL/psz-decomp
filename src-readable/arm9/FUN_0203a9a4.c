// FUN_0203a9a4 - readable. matched: src/arm9/FUN_0203a9a4.c
/* Release the PlayerActor's equipped Mag render object and optionally reset PB gauge. */
#include <psz_player.h>

void PlayerActor_UnequipMag(PlayerActor *actor, int clear_pb)
{
    MagMgr_ReleaseRender(MagMgr_GetInstance(), actor->mag_render);
    actor->mag_render = 0;
    if (clear_pb)
        actor->pb_gauge = 0;
    actor->mag_equip_type = 0;
}
