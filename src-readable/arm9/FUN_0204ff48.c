// FUN_0204ff48 - readable. matched: src/arm9/FUN_0204ff48.c
/* Resolve a target party actor by ID and capture its +0x34 payload word into the Mag effect host. */
#include <psz_stage_v4.h>

void MagEffectHost_CaptureTargetWord(MagEffectCallbackHostV4 *host, u32 target_id)
{
    if (host) {
        if (host) {
            void *slot = PartyActorMgr_GetSlotV4(g_PartyActorMgrV4, target_id);
            if (slot) {
                BattleActorObjV4 *actor = PartyActorMgr_ResolveObjV4(slot);
                if (actor)
                    STAGE_V4_COPY_OFFSET_WORD(host->target_payload, actor, BattleActorObjV4, payload_word);
            }
        }
    }
}
