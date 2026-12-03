// FUN_020b1d10 - readable. matched: src/arm9/FUN_020b1d10.c
/* Compute grind-scaled buff duration and class-indexed resistance bytes, then apply the buff to actor_id. */
#include "psz_game_v8.h"

#ifdef __cplusplus
extern "C" {
#endif

void PlayerBuff_ApplyByActorId(void *unused_ctx, int actor_id, int buff_level)
{
    if (G8Party_GetMemberKind(actor_id) == 1 || G8Party_GetMemberKind(actor_id) == 3) {
        void *target_actor = G8PartyActor_FindById(actor_id);
        if (target_actor) {
            G8BuffParamTable *params = 0;
            if (g_G8SkillModelBank)
                params = G8_SKILL_BANK_EXT(g_G8SkillModelBank)->buff_params;
            if (params) {
                G8BuffWeaponInfo wpn_info;
                int duration;
                if (G8_ACTOR_WEAPON_SUB(target_actor)->get_equipped_weapon(&wpn_info) == 1)
                    duration = params->base_secs * 30 +
                               (params->grind_bonus_secs * (((wpn_info.word_04 & (0x7f << 25)) >> 25) & 0x7f) * 30) / 100;
                else
                    duration = params->base_secs * 30;
                {
                    int class_kind = G8Actor_GetClassKind(target_actor);
                    if (class_kind > 0 && class_kind <= 4) {
                        G8BuffRequest req;
                        int class_idx = class_kind - 1;
                        req.resist[0] = params->resist_a[class_idx];
                        req.resist[1] = params->resist_b[class_idx];
                        req.resist[2] = params->resist_c[class_idx];
                        req.resist[3] = params->resist_d[class_idx];
                        G8BuffReq_Init(&req);
                        G8BuffReq_Apply(&req, G8Actor_GetBuffTargetId(target_actor), req.resist, duration, buff_level);
                        G8BuffReq_Finish(&req);
                    }
                }
            }
        }
    }
}

#ifdef __cplusplus
}
#endif
