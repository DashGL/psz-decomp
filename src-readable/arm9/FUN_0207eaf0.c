// FUN_0207eaf0 - readable. matched: src/arm9/FUN_0207eaf0.c
/* Emit a wave of child particles while active and spawn the one-shot kind-17 special burst effect when flagged. */
#include "psz_game_v8.h"

int WaveEmitter_TickSpawn(G8WaveEmitterObj *emitter)
{
    int base_status = G8WaveEmitter_BaseTick(emitter);
    int idx, spread, scale_val;
    void *spawned_child;
    G8FullEffectDesc child_desc, special_desc;
    VecFx32 size_vec, spawn_pos;
    if (!base_status && G8Hazard_IsMovingActive(emitter) && emitter->waves_remaining > 0) {
        for (idx = 0; idx < emitter->per_wave_count; ++idx) {
            G8FxDesc_Copy(&child_desc, emitter->template_desc);
            G8FxDesc_ResolveA(&child_desc, child_desc.effect_kind);
            G8FxDesc_ResolveB(&child_desc, child_desc.effect_kind);
            spread = emitter->pos_spread;
            if (emitter->waves_remaining == 1)
                spread = 0;
            spawned_child = G8Particle_SpawnChild(&child_desc, emitter->scale_base, emitter->scale_spread, spread);
            emitter->spawned_ptrs[idx + (emitter->waves_remaining - 1) * emitter->per_wave_count] = spawned_child;
        }
        --emitter->waves_remaining;
        if (emitter->emit_special_flag == 1 && !emitter->special_emitted) {
            G8FxDesc_Copy(&special_desc, emitter->template_desc);
            special_desc.effect_kind = 17;
            G8FxDesc_ResolveA(&special_desc, 17);
            G8FxDesc_ResolveB(&special_desc, special_desc.effect_kind);
            scale_val = emitter->scale_base + G8Rng_NextRangeU32(g_G8RngState_Dat, emitter->scale_spread);
            size_vec.x = scale_val;
            size_vec.y = scale_val;
            size_vec.z = scale_val;
            special_desc.scale = size_vec;
            vec3_set(&spawn_pos, emitter->pos.x,
                     (emitter->pos_spread / 2 + FX32_HALF) + emitter->pos.y, emitter->pos.z);
            special_desc.pos = spawn_pos;
            G8FxDesc_CommitSpecial(&special_desc, 0);
            emitter->special_emitted = 1;
        }
    }
    return base_status;
}
