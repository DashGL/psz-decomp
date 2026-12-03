// FUN_020ad974 - readable. matched: src/arm9/FUN_020ad974.c
/* Handle player interact input: prioritize stage switches, item pickups, special interactions, or fallback attack. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

int PlayerActor_HandleInteract(G8InteractPlayerActor *player, int skip_attack)
{
    G8PaletteActor *sub_actor = G8Player_GetSubActor(player, 3);
    int prompt_state = G8InteractPrompt_Consume(G8InteractPrompt_Get());
    G8InteractPrompt_Clear(G8InteractPrompt_Get(), 0);
    if (!player->interact_locked && player->idle_timer > 0x0f &&
        ((sub_actor && sub_actor->entry_count) ||
         G8StageObjReg_HasNearby(G8StageObjReg_GetInstance()) || G8Pickup_HasTarget())) {
        if (prompt_state == 1 || (!skip_attack && player->interact_locked)) {
            if (G8Player_TryAttackAction(player, 0, 0))
                return 1;
        } else if (!prompt_state) {
            if (G8StageObjReg_HasNearby(G8StageObjReg_GetInstance())) {
                G8StageObjReg_TriggerNearby(G8StageObjReg_GetInstance());
                player->interact_flags |= 2;
                player->idle_timer = 0;
                return 1;
            }
            if (G8Pickup_HasTarget()) {
                G8FieldMenu_OpenMode(g_G8FieldMenuCtrl, 8);
                return 1;
            }
            if (G8Player_TrySpecialInteract(player)) {
                player->on_special_interact();
                player->idle_timer = 0;
                return 1;
            }
        }
    } else if (!skip_attack) {
        if (G8Player_TryAttackAction(player, 0, 0))
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
