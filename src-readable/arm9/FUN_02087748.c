// FUN_02087748 - readable. matched: src/arm9/FUN_02087748.c
/* Mark a trigger slot active, build a default effect descriptor for the preset kind, and spawn it. */
#include <psz_game_v6.h>

void EffectTrigger_SpawnPreset(s32 unused_ctx, s32 slot_idx, s32 spawn_arg, s32 preset_idx)
{
    G6EffectSpawnReq req;
    s32 sub_idx;
    s32 slot_ptr = g_TriggerSlotTable[slot_idx];

    if (slot_ptr)
        G6_AS_DROP_SLOT_PTR(slot_ptr)->active_flag = 1;
    req.id_a = 0xffffu;
    req.id_b = 0xffffu;
    for (sub_idx = 0; sub_idx < 5; sub_idx++)
        req.sub_ids[sub_idx] = 0xffffu;
    req.delay_frames = -1;
    req.life_frames = -1;
    req.speed_fx = G6_FX32_ONE;
    req.spawn_flags = 0;
    vec3_set(&req.pos, 0, 0, 0);
    vec3_set(&req.scale, G6_FX32_ONE, G6_FX32_ONE, G6_FX32_ONE);
    req.rot_x = 0;
    req.rot_y = 0;
    req.rot_z = 0;
    req.rot_pad = 0;
    req.owner_id = -1;
    req.spawn_flags |= 2u;
    req.param_a = 0;
    req.effect_kind = 0x95;
    req.param_b = 0;
    req.param_c = 0;
    req.attach_kind = -1;
    req.attach_slot = -1;
    req.attach_bone = -1;
    req.attach_extra = -1;
    req.effect_kind = preset_idx + 2;
    req.owner_id = slot_idx;
    EffectSpawnReq_BindKind(&req, preset_idx + 2);
    EffectSpawnReq_LoadSpec(&req, req.effect_kind);
    EffectTrigger_SpawnDesc(&req, spawn_arg, preset_idx);
}
