// FUN_0203d1ec - readable. matched: src/arm9/FUN_0203d1ec.c
/* Send network action packet 27 using the player's embedded net-sync context and player ID. */
#include <psz_stage_ext.h>

void PlayerActor_SendNetAction(PlayerActorExt *actor)
{
    StageExt_NetSendAction27(actor->net_sync_ctx, actor->player_id);
}
