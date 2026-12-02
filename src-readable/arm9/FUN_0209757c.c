// FUN_0209757c - readable. matched: src/arm9/FUN_0209757c.c
/* Compute a randomized follow delay in frames based on descriptor kind and distance to target. */
#include <psz_ui_v4.h>

s32 NpcActionCtrl_CalcFollowDelay(NpcActionCtrl *ctrl, const NpcDelayDesc *delay_desc)
{
    if (delay_desc->kind == NPC_DELAY_KIND_MATCH && delay_desc->subkind == NPC_DELAY_SUBKIND_MATCH) {
        if (delay_desc->close_mode == NPC_DELAY_CLOSE_MODE) {
            s32 dist_sq = 0;

            FieldActor_CalcDistSq(&dist_sq, ctrl->owner_ref->actor_id, ctrl->target_id);
            if (dist_sq <= NPC_DELAY_CLOSE_DIST_SQ)
                return Rng_NextMod(NPC_DELAY_CLOSE_RAND) + NPC_DELAY_CLOSE_BASE;
            return 0;
        }
        return Rng_NextMod(NPC_DELAY_FAR_RAND) + NPC_DELAY_FAR_BASE;
    }
    return 0;
}
