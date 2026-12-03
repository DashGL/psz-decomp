// FUN_020add24 - readable. matched: src/arm9/FUN_020add24.c
// Tracks button-hold durations for the three active action-palette charge slots,
// updating the charge VFX and returning a bitmask of slots that reached full charge.
#include "psz_arm9_final_c.h"

int FUN_020add24(FcChargeActor *actor) {
    u16 completed = 0;
    u16 held = 0;
    int page = FC_HudGetActivePage(FC_HudMgrGetInstance());
    int duration, action;

    if (FC_StatsHasFastCharge(actor->equip_ctx) > 0)
        duration = FC_SCALE_CHARGE_FAST(actor->charge_base_frames);
    else
        duration = actor->charge_base_frames;

    action = FC_HudGetSlotAction(FC_HudMgrGetInstance(), 0);
    if (actor->rows[page].slot0 && actor->charge_frames_b == 0 && actor->charge_frames_x == 0 &&
        (!FC_ActorActionLocked(actor) || (action == 15 || action == 16))) {
        if (actor->active_charge_mask == 0 || actor->active_charge_mask == 1) {
            if (FC_PadIsHeld(1) && actor->action_state != 12) {
                if (actor->charge_frames_a < 255)
                    actor->charge_frames_a++;
                actor->charge_state_a = 3;
                actor->active_charge_mask = 1;
                held |= 1;
                if (actor->charge_fx) {
                    FC_ChargeFxSetSlot(actor->charge_fx, 0);
                    if (!FC_ActorIsAnimating(actor) && actor->charge_frames_a > 10)
                        FC_ChargeFxSetVisible(actor->charge_fx, 1);
                    else
                        FC_ChargeFxSetVisible(actor->charge_fx, 0);
                }
                if (FC_AS_INT(actor->charge_frames_a) > FC_CHARGE_THRESHOLD(actor->rows[page].slot0, duration)) {
                    completed |= 1;
                    actor->charge_state_a = 4;
                }
            } else if (FC_PadIsReleased(1) || actor->action_state == 12) {
                actor->charge_frames_a = 0;
                actor->charge_state_a = 5;
                if (actor->charge_fx) {
                    FC_ChargeFxSetVisible(actor->charge_fx, 0);
                    FC_ChargeFxReset(actor->charge_fx);
                }
            }
        }
    } else if (actor->charge_state_a == 3 || actor->charge_state_a == 4)
        actor->charge_state_a = 5;

    action = FC_HudGetSlotAction(FC_HudMgrGetInstance(), 1);
    if (actor->rows[page].slot1 && actor->charge_frames_a == 0 && actor->charge_frames_x == 0 &&
        (!FC_ActorActionLocked(actor) || (action == 15 || action == 16))) {
        if (actor->active_charge_mask == 0 || actor->active_charge_mask == 2) {
            if (FC_PadIsHeld(2) && actor->action_state != 12) {
                if (actor->charge_frames_b < 255)
                    actor->charge_frames_b++;
                actor->charge_state_b = 3;
                actor->active_charge_mask = 2;
                held |= 2;
                if (actor->charge_fx) {
                    FC_ChargeFxSetSlot(actor->charge_fx, 1);
                    if (!FC_ActorIsAnimating(actor) && actor->charge_frames_b > 10)
                        FC_ChargeFxSetVisible(actor->charge_fx, 1);
                    else
                        FC_ChargeFxSetVisible(actor->charge_fx, 0);
                }
                if (FC_AS_INT(actor->charge_frames_b) > FC_CHARGE_THRESHOLD(actor->rows[page].slot1, duration)) {
                    completed |= 2;
                    actor->charge_state_b = 4;
                }
            } else if (FC_PadIsReleased(2) || actor->action_state == 12) {
                actor->charge_frames_b = 0;
                actor->charge_state_b = 5;
                if (actor->charge_fx) {
                    FC_ChargeFxSetVisible(actor->charge_fx, 0);
                    FC_ChargeFxReset(actor->charge_fx);
                }
            }
        }
    } else if (actor->charge_state_b == 3 || actor->charge_state_b == 4)
        actor->charge_state_b = 5;

    action = FC_HudGetSlotAction(FC_HudMgrGetInstance(), 2);
    if (actor->rows[page].slot2 && actor->charge_frames_a == 0 && actor->charge_frames_b == 0 &&
        (!FC_ActorActionLocked(actor) || (action == 15 || action == 16))) {
        if (actor->active_charge_mask == 0 || actor->active_charge_mask == 2048) {
            if (FC_PadIsHeld(2048) && actor->action_state != 12) {
                if (actor->charge_frames_x < 255)
                    actor->charge_frames_x++;
                actor->charge_state_x = 3;
                actor->active_charge_mask = 2048;
                held |= 2048;
                if (actor->charge_fx) {
                    FC_ChargeFxSetSlot(actor->charge_fx, 2);
                    if (!FC_ActorIsAnimating(actor) && actor->charge_frames_x > 10)
                        FC_ChargeFxSetVisible(actor->charge_fx, 1);
                    else
                        FC_ChargeFxSetVisible(actor->charge_fx, 0);
                }
                if (FC_AS_INT(actor->charge_frames_x) > FC_CHARGE_THRESHOLD(actor->rows[page].slot2, duration)) {
                    completed |= 2048;
                    actor->charge_state_x = 4;
                }
            } else if (FC_PadIsReleased(2048) || actor->action_state == 12) {
                actor->charge_frames_x = 0;
                actor->charge_state_x = 5;
                if (actor->charge_fx) {
                    FC_ChargeFxSetVisible(actor->charge_fx, 0);
                    FC_ChargeFxReset(actor->charge_fx);
                }
            }
        }
    } else if (actor->charge_state_x == 3 || actor->charge_state_x == 4)
        actor->charge_state_x = 5;

    if (!held)
        actor->active_charge_mask = 0;
    if (completed && actor->charge_fx)
        FC_ChargeFxNotifyFull(actor->charge_fx);
    return completed;
}
