// FUN_0208f398 - readable. matched: src/arm9/FUN_0208f398.c
/* Dispatch a player attack input across combo states and weapon categories, invoke the virtual attack handler, and sync over net. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 Player_DispatchAttackInput(G9AttackDispatchActor *actor, s32 atk_arg, s32 net_arg)
{
    u8 rule_desc[20];
    s32 net_action;
    if (actor) {
        G9GameFlow_CopyRuleDesc(rule_desc, g_G9GameFlowCtx);
        if (!G9PartyRule_CheckMask(rule_desc, 0)) {
            net_action = actor->weapon_category;
            if (G9_ENUM_BOOL(net_action >= G9_WEAPON_CAT_RANGE_MIN && net_action <= G9_WEAPON_CAT_RANGE_MAX))
                G9Player_AimRangedInput(actor, atk_arg);
            G9Player_ResetComboState(actor, 0);
            if (G9_ENUM_BOOL(actor->action_flags & G9_ACTION_FLAG_SPECIAL_ATK)) {
                net_action = 8;
                actor->DoSpecialAtk(actor->target_yaw, atk_arg);
            } else {
                switch (actor->action_state) {
                case G9_ACTION_STATE_COMBO_A:
                    if (net_action == G9_WEAPON_CAT_NO_COMBO_A || net_action == G9_WEAPON_CAT_NO_COMBO_B)
                        return 0;
                    if (G9_ENUM_BOOL(actor->action_flags & G9_ACTION_FLAG_CHAIN_READY))
                        net_action = 5;
                    else
                        net_action = 2;
                    actor->DoAttack2(actor->target_yaw, atk_arg);
                    break;
                case G9_ACTION_STATE_COMBO_B:
                    if (net_action == G9_WEAPON_CAT_NO_COMBO_A || net_action == G9_WEAPON_CAT_NO_COMBO_B)
                        return 0;
                    if (G9_ENUM_BOOL(actor->action_flags & G9_ACTION_FLAG_CHAIN_READY))
                        net_action = 6;
                    else
                        net_action = 3;
                    actor->DoAttack3(actor->target_yaw, atk_arg);
                    break;
                default:
                    if (net_action == G9_WEAPON_CAT_SPECIAL_ALT) {
                        net_action = 9;
                        actor->DoAltAtk(actor->target_yaw, atk_arg);
                    } else {
                        if (G9_ENUM_BOOL(actor->action_flags & G9_ACTION_FLAG_CHAIN_READY))
                            net_action = 4;
                        else
                            net_action = 1;
                        actor->DoAttack1(actor->target_yaw, atk_arg);
                    }
                    break;
                }
            }
            actor->charge_state = G9PhotonMgr_GetChargeState(G9PhotonMgr_GetInstance());
            G9NetSync_SendPaEvent(g_G9PaNetSyncCtx, actor->actor_id, actor->target_yaw, net_action, atk_arg, net_arg);
            actor->charge_gauge = 0;
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
