// FUN_0206fe30 - readable. matched: src/arm9/FUN_0206fe30.c
/* Activate aura mode 1..4 on a field actor, respawn paired effects 70 and 71, play SFX 19, and log its actor ID. */
#include "psz_game_v8.h"

void FieldActor_ActivateAuraMode(G8AuraModeActor *actor, const void *spawn_pos, u32 unused_arg, u32 mode)
{
    int slot_idx;
    if (mode < G8_AURA_MODE_MIN || mode >= G8_AURA_MODE_LIMIT)
        return;
    if (G8Unit_IsBusy(actor))
        return;
    actor->active_mode = G8_AS_U8(mode);
    if (actor->fx_primary) {
        G8AttachedFx_Destroy(actor->fx_primary);
        actor->fx_primary = 0;
    }
    actor->fx_primary = G8AttachedFx_Spawn(actor, G8_AURA_FX_PRIMARY, spawn_pos, 0);
    if (actor->fx_primary)
        actor->fx_primary->mode = mode;
    if (actor->fx_secondary) {
        G8AttachedFx_Destroy(actor->fx_secondary);
        actor->fx_secondary = 0;
    }
    actor->fx_secondary = G8AttachedFx_Spawn(actor, G8_AURA_FX_SECONDARY, spawn_pos, 0);
    if (actor->fx_secondary)
        actor->fx_secondary->mode = mode;
    G8Sound_PlaySfx(0, G8_AURA_SFX_ID, 0, 0, -1);
    for (slot_idx = 0; slot_idx < G8_PARTY_SLOT_COUNT; slot_idx++) {
        u32 existing_id = actor->history_ids[slot_idx];
        if (existing_id != actor->actor_id) {
            if (existing_id == ~0u) {
                actor->history_ids[slot_idx] = actor->actor_id;
                break;
            }
        } else
            break;
    }
    actor->actor_state = G8_AURA_TARGET_STATE;
}
