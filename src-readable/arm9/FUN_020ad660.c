// FUN_020ad660 - readable. matched: src/arm9/FUN_020ad660.c
// Handles player pad input during active attack/action states: buffers combo
// inputs, turns facing during swing/PA windows, and triggers dodge cancels.
#include "psz_arm9_final_c.h"

void FUN_020ad660(FcActionPadActor *actor) {
    u32 command, mask, state;
    FcActionTimingRec *timing;
    int frame, delta;

    if (actor->input_mask & 2051) {
        command = -1;
        if (FC_PadIsPressed(1)) {
            command = FC_HudGetSlotAction(FC_HudMgrGetInstance(), 0);
            mask = 1;
        } else if (FC_PadIsPressed(2)) {
            command = FC_HudGetSlotAction(FC_HudMgrGetInstance(), 1);
            mask = 2;
        } else if (FC_PadIsPressed(2048)) {
            command = FC_HudGetSlotAction(FC_HudMgrGetInstance(), 2);
            mask = 2048;
        }
        if (command <= 3 && actor->action_state != 12)
            FC_PlayerBufferActionMask(actor, mask);
    }

    state = actor->action_state;
    if (state - 9U <= 2) {
        if (actor->lock_mode != 2) {
            if (FC_PadIsPressed(16))
                FC_PlayerStartTurnDir(actor, 16);
            else if (FC_PadIsHeld(16))
                actor->target_yaw = FC_ActorDirPadToYaw(actor, 16);
            else if (FC_PadIsPressed(32))
                FC_PlayerStartTurnDir(actor, 32);
            else if (FC_PadIsHeld(32))
                actor->target_yaw = FC_ActorDirPadToYaw(actor, 32);
            else if (FC_PadIsPressed(64))
                FC_PlayerStartTurnDir(actor, 64);
            else if (FC_PadIsHeld(64))
                actor->target_yaw = FC_ActorDirPadToYaw(actor, 64);
            else if (FC_PadIsPressed(128))
                FC_PlayerStartTurnDir(actor, 128);
            else if (FC_PadIsHeld(128))
                actor->target_yaw = FC_ActorDirPadToYaw(actor, 128);
        }
    } else if (state == 12) {
        timing = FC_ActorGetHitTargetRec(actor, actor->action_id);
        if (timing && !timing->lock_flag_a && !timing->lock_flag_b &&
            actor->lock_mode != 2 && actor->anim_ctrl) {
            frame = FC_ModelPartGetFrame(actor->anim_ctrl, 0);
            if ((timing->turn_start_frame << 12) <= frame && frame <= (timing->turn_end_frame << 12)) {
                if (FC_PadIsHeld(16))
                    actor->target_yaw = FC_ActorDirPadToYaw(actor, 16);
                else if (FC_PadIsHeld(32))
                    actor->target_yaw = FC_ActorDirPadToYaw(actor, 32);
                else if (FC_PadIsHeld(64))
                    actor->target_yaw = FC_ActorDirPadToYaw(actor, 64);
                else if (FC_PadIsHeld(128))
                    actor->target_yaw = FC_ActorDirPadToYaw(actor, 128);

                delta = FC_AS_INT(actor->target_yaw) - FC_AS_INT(actor->cur_yaw);
                if (delta > 32768)
                    delta = -(65536 - delta);
                else if (delta < -32768)
                    delta += 65536;

                if (delta > 0)
                    actor->saved_yaw_b += 256;
                else if (delta < 0)
                    actor->saved_yaw_b -= 256;
                {
                    u16 yaw = actor->saved_yaw_b;
                    FC_VOL_U16_WRITE(actor->saved_yaw_b, yaw);
                    actor->cur_yaw = yaw;
                    actor->target_yaw = actor->cur_yaw;
                }
            }
        }
    }

    timing = FC_ActorGetHitTargetRec(actor, actor->action_id);
    if (!timing || !actor->anim_ctrl || actor->action_state == 15 || actor->action_state == 12)
        return;
    frame = FC_ModelPartGetFrame(actor->anim_ctrl, 0);
    if ((timing->cancel_frame << 12) >= frame)
        return;
    actor->saved_yaw_a = actor->target_yaw;
    if (FC_PadIsPressed(1)) {
        if (FC_HudGetSlotAction(FC_HudMgrGetInstance(), 0) == 4)
            FC_PlayerStartCancelAction(actor, 0);
    } else if (FC_PadIsPressed(2)) {
        if (FC_HudGetSlotAction(FC_HudMgrGetInstance(), 1) == 4)
            FC_PlayerStartCancelAction(actor, 1);
    } else if (FC_PadIsPressed(2048)) {
        if (FC_HudGetSlotAction(FC_HudMgrGetInstance(), 2) == 4)
            FC_PlayerStartCancelAction(actor, 2);
    }
}
