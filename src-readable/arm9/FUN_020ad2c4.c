// FUN_020ad2c4 - readable. matched: src/arm9/FUN_020ad2c4.c
// Handles player pad input while action-locked (e.g. town/lobby), dispatching
// prompts, locked palette buttons, L/R dodge rolls, directional movement, and idle.
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FUN_020ad2c4(FcFieldPadActor *actor) {
    if (FC_PadIsPressed(1024)) {
        if (FC_FieldDropPromptActive(FC_FieldDropMgrGet())) {
            FC_FieldDropPromptConfirm(FC_FieldDropMgrGet());
            actor->hold_timer = 0;
            return;
        }
        if (FC_FieldChatPromptActive()) {
            FC_MenuEventDispatch(FC_MenuEventMgr, 8);
            return;
        }
        if (FC_PlayerTryInteract(actor) == 1) {
            actor->hold_timer = 0;
            return;
        }
    }
    if (FC_PadIsPressed(1) && actor->hold_timer > 15 && FC_PlayerHandleLockedPrimaryBtn(actor))
        return;
    if (FC_PadIsReleased(1) && actor->hold_timer > 15 && FC_PlayerTriggerLockedPalette(actor, 0, 1))
        return;
    if (FC_PadIsPressed(2) && actor->combo_timer > 9 && FC_PlayerTriggerLockedPalette(actor, 1, 0))
        return;
    if (FC_PadIsReleased(2) && actor->combo_timer > 9 && FC_PlayerTriggerLockedPalette(actor, 1, 1))
        return;
    if (FC_PadIsPressed(2048) && FC_PlayerTriggerLockedPalette(actor, 2, 0))
        return;
    if (FC_PadIsReleased(2048) && FC_PlayerTriggerLockedPalette(actor, 2, 1))
        return;

    if (FC_PadIsPressed(16)) {
        if (FC_PadIsHeld(512)) {
            if (FC_PadIsHeld(256))
                FC_PlayerStartDodge(actor, 6);
            else
                FC_PlayerStartDodge(actor, 2);
        } else
            FC_PlayerStartWalkDir(actor, 16);
    } else if (FC_PadIsHeld(16)) {
        if (FC_PadIsHeld(512)) {
            if (FC_PadIsHeld(256))
                FC_PlayerStartDodge(actor, 6);
            else
                FC_PlayerStartDodge(actor, 2);
        } else
            FC_PlayerHoldWalkDir(actor, 16, 2);
    } else if (FC_PadIsPressed(32)) {
        if (FC_PadIsHeld(512)) {
            if (FC_PadIsHeld(256))
                FC_PlayerStartDodge(actor, 5);
            else
                FC_PlayerStartDodge(actor, 1);
        } else
            FC_PlayerStartWalkDir(actor, 32);
    } else if (FC_PadIsHeld(32)) {
        if (FC_PadIsHeld(512)) {
            if (FC_PadIsHeld(256))
                FC_PlayerStartDodge(actor, 5);
            else
                FC_PlayerStartDodge(actor, 1);
        } else
            FC_PlayerHoldWalkDir(actor, 32, 2);
    } else if (FC_PadIsPressed(64)) {
        if (FC_PadIsHeld(512)) {
            if (FC_PadIsHeld(256))
                FC_PlayerStartDodge(actor, 4);
            else
                FC_PlayerStartDodge(actor, 0);
        } else
            FC_PlayerStartWalkDir(actor, 64);
    } else if (FC_PadIsHeld(64)) {
        if (FC_PadIsHeld(512)) {
            if (FC_PadIsHeld(256))
                FC_PlayerStartDodge(actor, 4);
            else
                FC_PlayerStartDodge(actor, 0);
        } else
            FC_PlayerHoldWalkDir(actor, 64, 1);
    } else if (FC_PadIsPressed(128)) {
        if (FC_PadIsHeld(512)) {
            if (FC_PadIsHeld(256))
                FC_PlayerStartDodge(actor, 7);
            else
                FC_PlayerStartDodge(actor, 3);
        } else
            FC_PlayerStartWalkDir(actor, 128);
    } else if (FC_PadIsHeld(128)) {
        if (FC_PadIsHeld(512)) {
            if (FC_PadIsHeld(256))
                FC_PlayerStartDodge(actor, 7);
            else
                FC_PlayerStartDodge(actor, 3);
        } else
            FC_PlayerHoldWalkDir(actor, 128, 1);
    } else {
        if (actor->charge_mask && !FC_ActorActionLocked(actor))
            FC_PlayerEnterChargeIdle(actor);
        else if ((actor->weapon_category == 6 || actor->weapon_category == 10) && actor->is_aim_mode() == 1)
            FC_PlayerEnterAimIdle(actor);
        else
            FC_PlayerEnterIdle(actor);
        if (actor->is_aim_mode() == 1) {
            u16 yaw = actor->cur_yaw;
            actor->saved_yaw_b = yaw;
            actor->target_yaw = yaw;
        }
        actor->move_dir_latch = -1;
    }
    ++actor->hold_timer;
}

#ifdef __cplusplus
}
#endif
