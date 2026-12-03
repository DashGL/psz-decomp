// FUN_020b314c - readable. matched: src/arm9/FUN_020b314c.c
/* Construct an ambient swarm controller, allocate its swarm agents (halved if configured), and bind models. */
#include <psz_ui_v7.h>

AmbientSwarmCtrl *AmbientSwarm_Ctor(AmbientSwarmCtrl *swarm, void *spawn_desc)
{
    s32 is_half;
    s32 spawn_cnt;

    FieldObj_InitBase(swarm, spawn_desc, SWARM_OBJ_KIND);
    is_half = 0;
    swarm->vtable = &g_AmbientSwarmVtable;
    swarm->config_count_ptr = swarm->spawn_desc->count_ptr;
    swarm->agent_pool = 0;
    swarm->agent_count = 0;
    swarm->state_a = 0;
    swarm->origin_a = g_Vec3ZeroConst;
    swarm->origin_b = g_Vec3ZeroConst;
    swarm->state_b = 0;
    swarm->state_c = 0;
    spawn_cnt = *swarm->config_count_ptr;
    if (spawn_cnt <= 0)
        spawn_cnt = SWARM_DEFAULT_COUNT;
    if (swarm->spawn_desc->half_density) {
        is_half = 1;
        spawn_cnt /= 2;
    }
    swarm->agent_count = spawn_cnt;
    swarm->agent_pool = UIV7_AS_PTR(u8, PoolAlloc_Array(swarm->agent_count, SWARM_AGENT_STRIDE, 8, SwarmAgent_Ctor, SwarmAgent_Dtor));
    if (swarm->agent_pool) {
        s32 idx;
        for (idx = 0; idx < swarm->agent_count; idx++) {
            s32 model_id = FieldObj_GetModelId(swarm);
            SwarmAgent_BindModel(swarm->agent_pool + idx * SWARM_AGENT_STRIDE, model_id, is_half);
        }
    }
    return swarm;
}
