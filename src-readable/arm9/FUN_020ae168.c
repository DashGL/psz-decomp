// FUN_020ae168 - readable. matched: src/arm9/FUN_020ae168.c
// Handles L+R hold input for Photon Blast summoning, aiming, peer chaining,
// and release/cancellation when the PB gauge is full.
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

int FUN_020ae168(FcPbInputActor *actor) {
    u32 area_words[5];
    FcStageAreaRecordView *area_rec;
    int idx, peer_id;

    if (actor->pb_gauge < 10000)
        return 0;
    if (FC_ActorActionLocked(actor) == 1 || actor->pb_type < 1 || actor->pb_type >= 5 ||
        FC_FLAG_IS_SET(actor->status_flags, 2048))
        return 0;

    area_rec = FC_STAGE_AREA_UNK_REC;
    area_words[0] = area_rec->area_words[0];
    area_words[1] = area_rec->area_words[1];
    area_words[2] = area_rec->area_words[2];
    area_words[3] = area_rec->area_words[3];
    area_words[4] = area_rec->area_words[4];
    if (FC_StageAreaBlocksPb(area_words))
        return 0;

    if (FC_PadIsHeld(256) && FC_PadIsHeld(512)) {
        switch (actor->action_state) {
        case 18:
            if (actor->pb_hold_frames >= actor->pb_ready_frames) {
                FC_PbSummonReady(actor, actor->pb_type);
                actor->action_state = 19;
                FC_ActorStopMotion(actor);
                actor->aim_step_timer = 0;
            }
            break;
        case 19:
            if (actor->pb_type != 1)
                break;
            if (FC_PadIsHeld(32)) {
                actor->cur_yaw += 512;
                actor->saved_yaw_b = actor->cur_yaw;
                actor->target_yaw = actor->cur_yaw;
                actor->saved_yaw_a = actor->target_yaw;
                if (actor->aim_step_timer > 10) {
                    FC_PbAimFxUpdate(actor->aim_fx_ctx, actor->participant_id, actor->pos_vec, actor->cur_yaw, 6);
                    actor->aim_step_timer = 0;
                }
            } else if (FC_PadIsHeld(16)) {
                actor->cur_yaw -= 512;
                actor->saved_yaw_b = actor->cur_yaw;
                actor->target_yaw = actor->cur_yaw;
                actor->saved_yaw_a = actor->target_yaw;
                if (actor->aim_step_timer > 10) {
                    FC_PbAimFxUpdate(actor->aim_fx_ctx, actor->participant_id, actor->pos_vec, actor->cur_yaw, 6);
                    actor->aim_step_timer = 0;
                }
            }
            ++actor->aim_step_timer;
            break;
        case 8:
            break;
        default:
            if (FC_ActorCanStartPb(actor) && !FC_PadIsHeld(1) && !FC_PadIsHeld(2) && !FC_PadIsHeld(2048)) {
                actor->chain_target_id = FC_PbChainPeerFind(actor->participant_id);
                peer_id = actor->chain_target_id;
                if (peer_id != -1) {
                    FC_PbChainJoin(actor, peer_id);
                    actor->action_state = 8;
                } else if (actor->pb_hold_frames == 10) {
                    for (idx = 0; idx < 4; ++idx) {
                        actor->chain_peers[idx] = -1;
                        actor->chain_flags[idx] = 0;
                    }
                    FC_PbSummonBegin(actor, actor->pb_type);
                    actor->action_state = 18;
                }
            } else {
                FC_ActorResetComboState(actor, 0);
                return 0;
            }
            break;
        }
        ++actor->pb_hold_frames;
        return 1;
    }

    switch (actor->action_state) {
    case 18:
        FC_PbSummonCancel(actor, actor->pb_type);
        actor->action_state = 0;
        break;
    case 19:
        FC_PbSummonRelease(actor, actor->pb_type);
        actor->status_flags |= 4;
        actor->action_state = 20;
        break;
    case 8:
        FC_PbChainLeave(actor, actor->chain_target_id);
        actor->chain_target_id = -1;
        FC_ActorSetFacingYaw(actor, actor->cur_yaw);
        break;
    }
    actor->pb_hold_frames = 0;
    return 0;
}

#ifdef __cplusplus
}
#endif
