// FUN_020a2d2c - readable. matched: src/arm9/FUN_020a2d2c.c
/* Handle breakable stage object lifecycle events (0..6): sync packets, hit/break SFX, and randomized debris VFX. */
#include "psz_game_v10.h"

void StageBreakable_OnEvent(G10BreakableObj *obj, int event_id)
{
    u8 code[4], packet[12];
    VecFx32 pos_a, pos_b, pos_c, scale, pos_e, pos_f, pos_d;
    G10DebrisEffectDesc eff_break, eff_pop;
    u32 rand_yaw;
    int sx, sy, sz;

    if (!event_id) {
        if (G10_StageIsPaused())
            return;
        if (G10_ENUM_BOOL(*obj->state_ptr & 1) != G10_BOOL_FALSE)
            return;
        if (obj->sync_flags & 1)
            return;
        G10_StageObjReadCode(code, obj);
        G10_BreakableBuildPacket(packet, code, G10_AS_S8(G10_StageObjGetId(obj)), 0);
        G10_NetQueueStagePacket(packet);
        obj->sync_flags |= 1;
    } else if (event_id == 2) {
        G10_StageObjPlayAnim(obj, G10_BreakableAnimName);
        if (G10_StageIsPaused())
            return;
        pos_a = obj->pos;
        G10_StagePlayPosSfx(4, 7, &pos_a);
    } else if (event_id == 3) {
        obj->hit_counter = 0;
        if (G10_StageIsPaused())
            return;
        pos_b = obj->pos;
        G10_StagePlayPosSfx(4, 13, &pos_b);
    } else if (event_id == 4) {
        G10_BreakableClearState(obj);
        if (G10_StageIsPaused())
            return;
        pos_c = obj->pos;
        G10_StagePlayPosSfx(4, 8, &pos_c);
        G10_ProjDescInit(G10_AS_VOID_PTR(&eff_break));
        rand_yaw = G10_LcgRandBound(G10_LcgStateDat, 0);
        sx = FX_Div(G10_LcgRandBound(G10_LcgStateDat, 4095), 20480) + 5325;
        sy = FX_Div(G10_LcgRandBound(G10_LcgStateDat, 4095), 20480) + 5325;
        sz = FX_Div(G10_LcgRandBound(G10_LcgStateDat, 4095), 20480) + 5325;
        eff_break.effect_id = 40;
        eff_break.pos = obj->pos;
        scale.x = sx;
        scale.y = sy;
        scale.z = sz;
        eff_break.scale = scale;
        eff_break.yaw = rand_yaw;
        G10_ProjSpawnObject(G10_AS_VOID_PTR(&eff_break), 0, 0);
        G10_StageTrapUpdateBeam(obj->model_ctrl);
    } else if (event_id == 5) {
        G10_BreakableClearState(obj);
        if (!G10_StageIsPaused()) {
            pos_d = obj->pos;
            G10_StagePlayPosSfx(4, 0, &pos_d);
            G10_ProjDescInit(G10_AS_VOID_PTR(&eff_pop));
            eff_pop.effect_id = 38;
            pos_e = obj->pos;
            pos_e.y += FX32_ONE;
            eff_pop.pos = pos_e;
            G10_ProjSpawnObject(G10_AS_VOID_PTR(&eff_pop), 0, 0);
        }
    } else if (event_id == 6)
        G10_BreakableClearState(obj);
    else if (event_id == 1) {
        if (!G10_StageIsPaused()) {
            pos_f = obj->pos;
            G10_StagePlayPosSfx(4, 7, &pos_f);
        }
    }
}
