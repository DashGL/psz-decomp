// FUN_0204ddd8 - readable. matched: src/arm9/FUN_0204ddd8.c
/* Resolve a technique kind (1..22) to its table category and charge variant, then validate and consume cast PP. */
#include "psz_game_v9.h"

static inline s32 g9_actor_is_npc_id(s32 actor_id)
{
    return G9_SELECT_BOOL(G9Actor_GetKind(G9_AS_U32(actor_id)) == G9_ACTOR_KIND_NPC);
}

static inline s32 g9_actor_is_player_id(s32 actor_id)
{
    return G9_SELECT_BOOL(G9Actor_GetKind(G9_AS_U32(actor_id)) == G9_ACTOR_KIND_PLAYER);
}

s32 Tech_TryConsumeCastPp(s32 actor_id, u32 tech_kind)
{
    s32 consumed = 0;
    s32 tech_cat = -1;
    s32 is_charged = 0;
    G9TechCasterActor *caster;
    G9TechParamSplit14 param_rec;
    G9TechParam6 active_part;
    switch (tech_kind) {
    case 1:  tech_cat = 0; break;
    case 2:  tech_cat = 0; is_charged = 1; break;
    case 3:  tech_cat = 1; break;
    case 4:  tech_cat = 1; is_charged = 1; break;
    case 5:  tech_cat = 2; break;
    case 6:  tech_cat = 2; is_charged = 1; break;
    case 7:  tech_cat = 3; break;
    case 8:  tech_cat = 3; is_charged = 1; break;
    case 9:  tech_cat = 4; break;
    case 10: tech_cat = 4; is_charged = 1; break;
    case 11: tech_cat = 5; break;
    case 12: tech_cat = 5; is_charged = 1; break;
    case 13: tech_cat = 6; break;
    case 14: tech_cat = 6; is_charged = 1; break;
    case 15: tech_cat = 7; break;
    case 16: tech_cat = 7; is_charged = 1; break;
    case 17: tech_cat = 8; break;
    case 18: tech_cat = 8; is_charged = 1; break;
    case 19: tech_cat = 9; break;
    case 20: tech_cat = 9; is_charged = 1; break;
    case 21: tech_cat = 10; break;
    case 22: tech_cat = 10; is_charged = 1; break;
    }
    if (tech_cat != -1) {
        caster = G9_AS_TECH_CASTER(G9Actor_FindById(G9_AS_U32(actor_id)));
        if (g9_actor_is_npc_id(actor_id) || (caster && !G9Player_NeedsPpCheck(caster)))
            consumed = 1;
        else if (g9_actor_is_player_id(actor_id)) {
            s32 tech_lv = G9Actor_GetTechLevel(actor_id, tech_kind);
            if (tech_lv > 0) {
                param_rec = *G9_AS_TECH_SPLIT14(G9ParamTable_GetEntry(tech_cat, tech_lv));
                active_part = param_rec.normal_part;
                if (is_charged) {
                    active_part.bytes[0] = param_rec.charged_part.bytes[0];
                    active_part.bytes[1] = param_rec.charged_part.bytes[1];
                    active_part.bytes[2] = param_rec.charged_part.bytes[2];
                    active_part.bytes[3] = param_rec.charged_part.bytes[3];
                    active_part.bytes[4] = param_rec.charged_part.bytes[4];
                    active_part.bytes[5] = param_rec.charged_part.bytes[5];
                }
                if (caster) {
                    s32 pp_save = G9Inventory_GetUnitBonus(caster->inv_ctx, G9_TECH_UNIT_PP_SAVE);
                    consumed = G9Player_TryConsumePp(caster, active_part.bytes[1], pp_save);
                }
            }
        }
    }
    return consumed;
}
