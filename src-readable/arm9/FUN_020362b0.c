// FUN_020362b0 - readable. matched: src/arm9/FUN_020362b0.c
/* Resolve the target party actor and play an emote mapped from the 2-entry emote ID table. */
#include <psz_stage_v4.h>

void StageEmote_DispatchFromCmd(StageEmoteCmdV4 *cmd)
{
    void *actor = PartyActorMgr_ResolveObjV4(PartyActorMgr_GetSlotV4(*g_PartyActorMgrSlotV4, cmd->actor_id));
    if (actor) {
        s32 emote_slot = cmd->emote_idx;
        if (emote_slot >= 0 && emote_slot < 2)
            StageActor_PlayEmoteV4(actor, 0, g_StageEmoteIdTableV4[emote_slot], cmd->emote_param);
    }
}
