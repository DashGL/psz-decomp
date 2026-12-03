// FUN_0208f544 - readable. matched: src/arm9/FUN_0208f544.c
/* Validate and spend PP (accounting for PP-save units) to execute a Photon Art, resetting charge and sending net sync. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 Player_ExecutePhotonArt(G9PaActorObj *actor, s32 pa_arg, s32 net_arg)
{
    u8 equip_info[0x10];
    u8 rule_desc[0x14];
    s32 pp_cost, pp_save;
    do {
        if (!actor || (!G9Player_GetActivePaId(actor) && actor->weapon_category))
            break;
        G9GameFlow_CopyRuleDesc(rule_desc, g_G9GameFlowPtr);
        if (G9PartyRule_CheckMask(rule_desc, 0))
            break;
        {
            s32 weapon_cat = actor->weapon_category;
            pp_cost = G9PaTable_GetEntry(weapon_cat, G9Player_GetActivePaId(actor))[2];
        }
        if (actor->cur_pp < pp_cost && !g9_pa_is_npc(actor) && G9Player_NeedsPpCheck(actor))
            break;
        pp_save = 0;
        if (actor->inv_sub.GetEquippedWeaponInfo(equip_info) && equip_info[0] == 0) {
            if (g9_pa_is_melee(equip_info[1]))
                pp_save = G9Inventory_GetUnitBonus(&actor->inv_sub, G9_PA_UNIT_PP_SAVE);
            else if (g9_pa_is_ranged(equip_info[1]))
                pp_save = G9Inventory_GetUnitBonus(&actor->inv_sub, G9_PA_UNIT_PP_SAVE);
        }
        pp_cost = G9Player_TryConsumePp(actor, pp_cost, pp_save);
        if (g9_pa_is_npc(actor))
            pp_cost = 1;
        if (pp_cost == 1) {
            actor->charge_state = G9PhotonMgr_GetChargeState(G9PhotonMgr_GetInstance());
            actor->StartPhotonArt(actor->target_yaw, pa_arg);
            G9NetSync_SendPaEvent(g_G9PaNetSyncCtx, actor->actor_id, actor->target_yaw, G9_PA_NET_EVENT_ID, pa_arg, net_arg);
            actor->charge_gauge = 0;
        }
        return pp_cost;
    } while (0);
    return 0;
}

#ifdef __cplusplus
}
#endif
