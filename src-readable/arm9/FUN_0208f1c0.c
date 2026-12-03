// FUN_0208f1c0 - readable. matched: src/arm9/FUN_0208f1c0.c
/* Dispatch a player action palette slot (0..2) to its mapped handler or default attack with lock-on target. */
#include <psz_ui_v7.h>

s32 PlayerAction_DispatchSlot(ActionPlayerActor *player, s32 slot_idx)
{
    s32 action_id = ActionPalette_GetActionId(ActionPalette_GetMgr(), slot_idx);

    if (action_id >= 0 && action_id < ACTION_PALETTE_MAX) {
        if (action_id) {
            ActionLockList *lock_list = 0;
            s32 target_id = -1;
            s32 target_kind = 0;
            switch (slot_idx) {
            case 0:
                lock_list = PlayerLock_GetList(player, 0);
                break;
            case 1:
                lock_list = PlayerLock_GetList(player, 1);
                break;
            case 2:
                lock_list = PlayerLock_GetList(player, 2);
                break;
            }
            if (lock_list && lock_list->active_count) {
                ActionLockEntry *lock_entry = PlayerLock_GetEntry(lock_list, 0);
                if (lock_entry) {
                    target_id = lock_entry->target_id;
                    target_kind = lock_entry->target_kind;
                }
            }
            if (action_id == ACTION_PALETTE_TECH_SLOT)
                PlayerAction_ExecTech(player, UIV7_TO_S8(slot_idx), target_id, target_kind);
            else {
                if (player->class_id == PLAYER_CLASS_FORCE_ALT && !Pad_IsHeld(PAD_MASK_L_HOLD) && Pad_IsHeld(PAD_MASK_R_HOLD))
                    player->action_flags |= ACTOR_FLAG_ACTION_ALT;
                else
                    player->action_flags &= ~ACTOR_FLAG_ACTION_ALT;
                return g_PlayerActionHandlers[action_id](player, UIV7_TO_S8(slot_idx), target_id, target_kind);
            }
        } else
            return PlayerAction_DefaultAttack(player);
    }
    return 0;
}
