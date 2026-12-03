// FUN_0206f810 - readable. matched: src/arm9/FUN_0206f810.c
/* Spawn burst effect 0x35 and popup kind 7 on a valid party player, then play weapon-matched positional or fallback SFX. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerActor_TriggerBurstFx(G8BurstPlayerActor *player)
{
    if (G8Party_IsMemberValid(player->actor_id) != 1)
        return;
    G8Vec3Union fx_pos;
    vec3_copy(G8_AS_VEC3_PTR(&fx_pos), G8_AS_VEC3_PTR(&player->pos));
    fx_pos.y = FX32_ONE;
    G8BurstEffectDesc fx_desc;
    G8EffectInitBuf_Reset(&fx_desc);
    fx_desc.effect_kind = 0x35;
    fx_desc.owner_id = player->actor_id;
    fx_desc.pos = fx_pos;
    fx_desc.rot_y = player->yaw;
    fx_desc.rot_y = player->yaw;
    G8Effect_SpawnFromInitBuf(&fx_desc, 0, 0);
    G8Vec3Union popup_pos;
    popup_pos.x = player->pos.x;
    popup_pos.y = FX32_ONE;
    popup_pos.z = player->pos.z;
    G8PopupSpawnReq req;
    G8PopupReq_Init(&req);
    req.kind = 7;
    req.duration = 0x0a;
    G8Vec3_CopyFromPtr(&req.pos, G8_AS_VEC3_PTR(&popup_pos));
    G8PopupMgr_Push(G8PopupMgr_GetInstance(), &req);
    if (G8_SELECT_BOOL(player->action_flags & 0x200000u))
        G8Sound_PlaySfx(1, 0x1f, 0, 0, -1);
    else {
        int sfx_pair[3];
        int wpn_box[4];
        if (player->wpn_sub.get_weapon_box(wpn_box) &&
            G8Sound_LookupWeaponHit(sfx_pair, player->actor_id, wpn_box)) {
            G8Vec3Union sfx_pos;
            s16 scr_xy[2];
            vec3_copy(G8_AS_VEC3_PTR(&sfx_pos), G8_AS_VEC3_PTR(&player->pos));
            G8AudioPos_ProjectScreen(scr_xy, G8AudioPos_GetInstance(), G8_AS_VEC3_PTR(&sfx_pos), 0);
            G8Sound_PlaySfx(sfx_pair[0], sfx_pair[1], scr_xy[0], scr_xy[1], player->actor_id);
        } else
            G8Sound_PlaySfx(1, 0x1f, 0, 0, -1);
    }
}

#ifdef __cplusplus
}
#endif
