// FUN_0204b29c - readable. matched: src/arm9/FUN_0204b29c.c
/* Initialize a mode-3 effect node with full XYZ rotation updates and register it with the aura manager. */
#include <psz_game_v6.h>

void EffectNode_SpawnMode3(G6AuraEffect *effect, G6EffectSpawnReq *req, s32 state_flag)
{
    effect->mode = 3;
    EffectNode_CopyHeader(effect->sub_base, req);
    effect->timer = 0;
    if (!(req->spawn_flags & G6_EFFECT_FLAG_NO_LIFE))
        effect->speed_fx = G6_AS_U32(req->speed_fx);
    effect->delay_fx = req->delay_frames << G6_FX32_SHIFT;
    effect->life_fx = req->life_frames << G6_FX32_SHIFT;
    effect->scale = req->scale;
    effect->pos = req->pos;
    effect->rot_x = req->rot_x;
    EffectNode_RefreshTransform(effect);
    effect->rot_y = req->rot_y;
    EffectNode_RefreshTransform(effect);
    effect->rot_z = req->rot_z;
    EffectNode_RefreshTransform(effect);
    EffectNode_RefreshTransform(effect);
    EffectNode_SetColorParams(effect, G6_AS_U32(req->attach_slot),
                              G6_AS_U32(req->attach_bone), G6_AS_U32(req->attach_extra));
    effect->step_kind = req->param_a;
    ActionQueue_Reset(effect->link_sub);
    effect->state_flag = state_flag;
    effect->ctrl_flags = req->spawn_flags;
    effect->aux_handle = -1;
    effect->attach_kind = req->attach_kind;
    if (effect->attach_kind != -1)
        effect->step_kind = 1;
    if (effect->delay_fx < 0 && effect->attach_a >= 0 && effect->attach_b >= 0)
        EffectNode_FinalizeSpawn(effect);
    AuraMgr_RegisterEffect(AuraMgr_GetInstance(), effect);
}
