// FUN_020477f0 - readable. matched: src/arm9/FUN_020477f0.c
/* Initialize a hazard effect's cylinder collision volume and register it when owned by a player or ally NPC. */
#include "psz_game_v9.h"

void Effect_InitHazardVolume(G9HazardEffect *effect, G9HazardRequest *request)
{
    VecFx32 vol_desc, init_pos;
    u32 cyl_center[2], rule_desc[5], vol_args[2];
    G9Effect_InitFromRequest(effect, request, 0);
    effect->req_param = request->param_word;
    effect->anim_mode = G9_HAZARD_STATE_ACTIVE;
    vec3_set(&init_pos, effect->pos.x, effect->pos.y, effect->pos.z);
    effect->pos = init_pos;
    cyl_center[0] = G9_AS_U32(effect->pos.x);
    cyl_center[1] = G9_AS_U32(effect->pos.z);
    G9ColCyl_Init(effect->cyl_shape, cyl_center, G9_HAZARD_CYL_RADIUS);
    G9ColVol_Init(effect->col_vol);
    G9ColShape_Copy(effect->col_copy, effect->cyl_shape);
    effect->col_height = G9_HAZARD_COL_HEIGHT;
    effect->hit_target_id = -1;
    if (G9Actor_IsLocalPlayer(effect->owner_id) || G9Actor_IsAllyNpc(effect->owner_id)) {
        vol_desc = g_G9HazardVolTemplate;
        vol_desc.x = 1;
        vol_desc.y = 6;
        G9GameFlow_CopyRuleDesc(rule_desc, g_G9GameFlowCtx);
        if (!G9PartyRule_IsPvpBlocked(rule_desc))
            effect->flags |= G9_HAZARD_FLAG_NO_PVP;
        crt_clear(G9_AS_U8_PTR(vol_args), 8);
        vol_args[1] = effect->owner_id;
        G9Effect_RegisterHazardVol(effect, effect->col_vol, &vol_desc, vol_args);
    }
}
