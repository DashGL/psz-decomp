// FUN_020acdcc - readable. matched: src/arm9/FUN_020acdcc.c
// Handles normal field pad input for interaction prompts, palette actions,
// directional movement, confusion walk, idle transitions, and alt-weapon fire.
#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void FUN_020acdcc(FcFieldPadActor *actor) {
    void *interact_slot;
    FcHitSlotEntry *entry;
    FcInteractObj *interact_obj;
    u8 *window_info;
    int input_disabled, alt_fire, actions_blocked, entered_idle;

    FC_HudGetActivePage(FC_HudMgrGetInstance());
    interact_slot = FC_ActorGetHitSlot(actor, 3);
    input_disabled = (actor->status_flags & 2048) != 0;
    alt_fire = 0;
    if (actor->is_aim_mode()) {
        int is_alt_weapon = (actor->weapon_category == 8 || actor->weapon_category == 11);
        if (is_alt_weapon)
            alt_fire = 1;
    }
    if (input_disabled || alt_fire)
        actions_blocked = 1;
    else
        actions_blocked = 0;
    entered_idle = 0;

    if (!input_disabled && FC_PadIsPressed(1024)) {
        if (FC_FieldDropPromptActive(FC_FieldDropMgrGet())) {
            FC_FieldDropPromptConfirm(FC_FieldDropMgrGet());
            actor->hold_timer = 0;
            return;
        }
        if (FC_FieldChatPromptActive()) {
            FC_MenuEventDispatch(FC_MenuEventMgr, 8);
            return;
        }
        if (FC_PlayerTryInteract(actor))
            return;
    } else if (!input_disabled && FC_PadIsHeld(1024)) {
        if (FC_FieldDropPromptActive(FC_FieldDropMgrGet())) {
            if (actor->hold_timer > 8) {
                FC_FieldDropPromptConfirm(FC_FieldDropMgrGet());
                actor->hold_timer = 0;
                return;
            }
        } else {
            if (interact_slot) {
                entry = FC_HitSlotGetEntry(interact_slot, 0);
                if (entry) {
                    interact_obj = FC_InteractObjFind(entry->target_handle);
                    if (interact_obj && interact_obj->kind == 1 && FC_PlayerTryInteract(actor))
                        return;
                }
                actor->hold_timer = 6;
            } else
                actor->hold_timer = 6;
        }
    }

    if (actor->action_cooldown < 15 && !actor->is_aim_mode()) {
        u16 yaw = actor->cur_yaw;
        actor->saved_yaw_b = yaw;
        actor->target_yaw = yaw;
        actor->saved_yaw_a = actor->target_yaw;
    } else if ((!actions_blocked && FC_PadIsPressed(1) && FC_PlayerHandlePrimaryBtn(actor, actions_blocked)) ||
               (!actions_blocked && FC_PadIsReleased(1) && actor->hold_timer > 15 && FC_PlayerTriggerPalette(actor, 0, 1)) ||
               (actor->combo_timer > 9 && !actions_blocked && FC_PadIsPressed(2) && FC_PlayerTriggerPalette(actor, 1, 0)) ||
               (actor->combo_timer > 9 && !FC_PadIsHeld(1024) && !actions_blocked && FC_PadIsReleased(2) && FC_PlayerTriggerPalette(actor, 1, 1)) ||
               (!actions_blocked && FC_PadIsPressed(2048) && FC_PlayerTriggerPalette(actor, 2, 0)) ||
               (!actions_blocked && FC_PadIsReleased(2048) && !FC_PadIsHeld(1024) && FC_PlayerTriggerPalette(actor, 2, 1))) {
    } else if (actor->confuse_dir)
        FC_PlayerHandleConfuseWalk(actor);
    else if (FC_PadIsPressed(16))
        FC_PlayerStartWalkDir(actor, 16);
    else if (FC_PadIsHeld(16))
        FC_PlayerHoldWalkDir(actor, 16, 2);
    else if (FC_PadIsReleased(16))
        FC_PlayerStopWalkDir(actor);
    else if (FC_PadIsPressed(32))
        FC_PlayerStartWalkDir(actor, 32);
    else if (FC_PadIsHeld(32))
        FC_PlayerHoldWalkDir(actor, 32, 2);
    else if (FC_PadIsReleased(32))
        FC_PlayerStopWalkDir(actor);
    else if (FC_PadIsPressed(64))
        FC_PlayerStartWalkDir(actor, 64);
    else if (FC_PadIsHeld(64))
        FC_PlayerHoldWalkDir(actor, 64, 1);
    else if (FC_PadIsReleased(64))
        FC_PlayerStopWalkDir(actor);
    else if (FC_PadIsPressed(128))
        FC_PlayerStartWalkDir(actor, 128);
    else if (FC_PadIsHeld(128))
        FC_PlayerHoldWalkDir(actor, 128, 1);
    else if (FC_PadIsReleased(128))
        FC_PlayerStopWalkDir(actor);
    else {
        if (actor->charge_mask && !FC_ActorActionLocked(actor))
            FC_PlayerEnterChargeIdle(actor);
        else if ((actor->weapon_category == 6 || actor->weapon_category == 10) && actor->is_aim_mode() == 1)
            FC_PlayerEnterAimIdle(actor);
        else
            FC_PlayerEnterIdle(actor);
        {
            u16 yaw = actor->cur_yaw;
            actor->saved_yaw_b = yaw;
            actor->target_yaw = yaw;
            actor->saved_yaw_a = actor->target_yaw;
        }
        entered_idle = 1;
    }

    if (alt_fire && (window_info = FC_ActorGetHitWindowBytes(actor, 14))) {
        if (FC_PadIsPressed(1) && FC_FieldDropPromptActive(FC_FieldDropMgrGet())) {
            FC_FieldDropPromptConfirm(FC_FieldDropMgrGet());
            actor->input_flags |= 2;
            actor->hold_timer = 0;
        } else if ((window_info[0] < actor->action_cooldown || entered_idle == 1) && FC_PadIsPressed(1)) {
            FC_PlayerTriggerAltPalette(actor, 0, 0);
            actor->action_cooldown = 0;
        } else if (FC_PadIsReleased(1))
            FC_PlayerTriggerAltPalette(actor, 0, 1);
        else if ((window_info[0] < actor->action_cooldown || entered_idle == 1) && actor->combo_timer > 9 && FC_PadIsPressed(2)) {
            FC_PlayerTriggerAltPalette(actor, 1, 0);
            actor->action_cooldown = 0;
        } else if (actor->combo_timer > 9 && FC_PadIsReleased(2))
            FC_PlayerTriggerAltPalette(actor, 1, 1);
        else if ((window_info[0] < actor->action_cooldown || entered_idle == 1) && FC_PadIsPressed(2048)) {
            FC_PlayerTriggerAltPalette(actor, 2, 0);
            actor->action_cooldown = 0;
        } else if (FC_PadIsReleased(2048))
            FC_PlayerTriggerAltPalette(actor, 2, 1);
    }

    if (actor->action_cooldown < 255)
        actor->action_cooldown++;
    actor->hold_timer++;
}

#ifdef __cplusplus
}
#endif
