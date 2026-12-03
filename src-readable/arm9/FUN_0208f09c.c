// FUN_0208f09c - readable. matched: src/arm9/FUN_0208f09c.c
/* Resolve the palette command for chain_slot (0..2), reset charge FX, update hold flags, and dispatch its handler. */
#include "psz_game_v8.h"

int G8CombatActor_ChainAttack(void *actor_ptr, int chain_slot)
{
    G8ActionDispatchActor *actor = G8_AS_ACTION_DISPATCH(actor_ptr);
    int cmd_id = G8InteractPrompt_Clear(G8InteractPrompt_Get(), chain_slot);
    if (cmd_id >= 0 && cmd_id < 0x2c) {
        actor->queued_cmd = 0;
        if (cmd_id) {
            G8PaletteActor *sub_actor = 0;
            int slot_param_a = -1;
            int slot_param_b = 0;
            switch (chain_slot) {
            case 0:
                sub_actor = G8Player_GetSubActor(actor, 0);
                break;
            case 1:
                sub_actor = G8Player_GetSubActor(actor, 1);
                break;
            case 2:
                sub_actor = G8Player_GetSubActor(actor, 2);
                break;
            }
            if (sub_actor && sub_actor->entry_count) {
                s32 *slot_data = G8PaletteActor_GetSlotData(sub_actor, 0);
                if (slot_data) {
                    slot_param_a = slot_data[0x10];
                    slot_param_b = slot_data[0x0c];
                }
            }
            if (actor->charge_fx) {
                G8ChargeFx_SetMode(actor->charge_fx, 0);
                G8ChargeFx_Reset(actor->charge_fx);
            }
            actor->input_hist[0] = 0;
            actor->input_hist[1] = 0;
            actor->input_hist[2] = 0;
            actor->input_hist[3] = 0;
            actor->combo_flag_a = 1;
            actor->combo_flag_b = actor->combo_flag_a;
            if (actor->sub_state == 0x0a && !G8Input_IsHeld(0x400) && G8Input_IsHeld(0x200))
                actor->action_flags |= 0x400000u;
            else
                actor->action_flags &= ~0x400000u;
            return g_G8CombatActionTable[cmd_id](actor, G8_AS_S8(chain_slot), slot_param_a, slot_param_b);
        } else
            return G8Player_TrySpecialInteract(actor);
    }
    return 0;
}
