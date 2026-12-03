// FUN_020adb08 - readable. matched: src/arm9/FUN_020adb08.c
// Runs the top-level per-frame player input controller: updates confusion,
// charge gauge, Photon Blast input, lock-on mode, and field/action pad dispatch.
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FUN_020adb08(FcPlayerTickActor *actor) {
    FcTickItem equip_copy;

    if (FC_FLAG_IS_SET(actor->status_flags, 4096)) {
        if (actor->confuse_timer <= 0) {
            actor->confuse_dir = FC_RngRandRange(9);
            actor->confuse_timer = FC_RngRandRange(15);
        } else
            actor->confuse_timer--;
    } else {
        actor->confuse_dir = 0;
        actor->confuse_timer = 0;
    }

    if (FC_ActorIsLocalPlayer(actor) == 1) {
        if (FC_FLAG_IS_CLEAR(actor->status_flags, 2048))
            FC_PlayerUpdateCharge(actor);
        if (FC_PlayerUpdatePbInput(actor) || FC_ActorIsIncapacitated(actor)) {
            if (actor->charge_fx) {
                FC_ChargeFxDestroy(actor->charge_fx);
                actor->charge_fx = 0;
            }
            actor->lock_mode = 0;
            return;
        }
        if (actor->control_timer >= 6 && !FC_ActorIsAnimating(actor)) {
            actor->lock_mode = 0;
            if (!FC_PadIsHeld(1024) && FC_PadIsHeld(512) && !FC_ActorActionLocked(actor)) {
                equip_copy = actor->equip_item;
                if (FC_AS_U32(actor->lock_hold_frames) > 10 ||
                    (FC_TICK_ITEM_CAT(equip_copy) == 10 && actor->action_state != 3) ||
                    (FC_TICK_ITEM_CAT(equip_copy) == 6 && actor->action_state != 3)) {
                    if (FC_ActorIsFirstPersonAim(actor) == 1)
                        actor->lock_mode = 2;
                    else
                        actor->lock_mode = 1;
                }
                actor->lock_hold_frames++;
            } else
                actor->lock_hold_frames = 0;

            actor->input_mask = 0;
            if (FC_PadIsPressed(512) || !FC_PadIsHeld(512))
                actor->saved_yaw_b = actor->target_yaw;
            actor->status_flags &= ~128U;
            if (FC_FLAG_IS_CLEAR(actor->status_flags, 16384))
                actor->move_speed = actor->base_move_speed;
            if (FC_FLAG_IS_SET(FC_STAGE_AREA_FLAGS, 1024)) {
                if (FC_ActorActionLocked(actor) == 1)
                    FC_PlayerHandleLockedPad(actor);
                else
                    FC_PlayerHandleFieldPad(actor);
            }
            FC_ActorUpdateMove(actor);
        } else {
            FC_PlayerHandleActionPad(actor);
            if (actor->charge_fx)
                FC_ChargeFxSetVisible(actor->charge_fx, 0);
        }
    } else
        actor->tick_non_local();
}

#ifdef __cplusplus
}
#endif
