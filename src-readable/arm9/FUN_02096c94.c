// FUN_02096c94 - readable. matched: src/arm9/FUN_02096c94.c
/* Construct an AI ally brain, allocate its child controller, and equip its primary and 4 slot presets from the AI DB. */
#include "psz_game_v8.h"

G8AiAllyBrain *AiAllyBrain_Ctor(G8AiAllyBrain *brain, G8AiAllyInput *input, void *mgr, void *handle)
{
    void *child_obj;
    void *ally_actor;
    int zero_base = 0;
    brain->ally_id = input->ally_id;
    brain->manager = mgr;
    brain->handle = handle;
    brain->target_id = -1;
    brain->engage_dist = 16384;
    brain->follow_dist = FX32_ONE;
    brain->cmd_pair.a = g_G8AiDefaultPair[0];
    brain->cmd_pair.b = g_G8AiDefaultPair[1];
    brain->state_30 = 0;
    brain->state_34 = 0;
    brain->state_38 = 0;
    brain->child_ctrl = 0;
    brain->home_pos = g_G8ZeroVec3;
    brain->personality_roll = zero_base + G8Rand_NextMod(3);
    brain->flags = 0;
    G8_ThumbCpuFillFast(0, brain->slot_buf, sizeof(brain->slot_buf));
    G8AiSub_Init(brain->sub_state);
    child_obj = psz_new(20);
    if (child_obj)
        child_obj = G8AiChild_Init(child_obj, brain->state_34, brain);
    brain->child_ctrl = child_obj;
    brain->flags |= 1;
    brain->flags |= 2;
    brain->flags |= 4;
    ally_actor = G8AiHandle_GetActor(brain->handle);
    if (ally_actor) {
        int primary_item[4];
        u32 slot_idx;
        G8PartySub_ResetBC(primary_item);
        if (G8AiPresetDB_GetPrimary(G8AiPresetDB_Get(), primary_item, brain->ally_id))
            G8AiActor_SetPrimary(ally_actor, primary_item);
        for (slot_idx = 0; slot_idx < 4; slot_idx++) {
            int slot_item[4];
            G8PartySub_ResetBC(slot_item);
            if (G8AiPresetDB_GetSlot(G8AiPresetDB_Get(), slot_item, brain->ally_id, slot_idx))
                G8AiActor_SetSlot(ally_actor, slot_item, slot_idx);
        }
    }
    return brain;
}
