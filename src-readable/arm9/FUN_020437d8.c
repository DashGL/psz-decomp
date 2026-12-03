// FUN_020437d8 - readable. matched: src/arm9/FUN_020437d8.c
/* Execute a combat exchange between attacker and defender interfaces, resolving accuracy, damage, and hit logs. */
#define FB_SELF_020437D8
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void Combat_ExecuteHit(int attacker_id, int attack_index, int defender_id, int defense_index, int *damage_out)
{
    int defense[29], attack[59];
    FbCombatDamage attacker_dmg, defender_dmg;
    FbCombatContext ctx;
    int attack_changed, defense_changed, distance;
    FbICombat *attacker_iface, *defender_iface;
    int atk_kind, range_val;

    if (damage_out)
        *damage_out = 0;

    if (FbEntity_IsValidPlayer(defender_id) || FbEntity_IsValidAttacker(defender_id)) {
        FbNetDmg_Init(&attacker_dmg);
        FbNetDmg_Init(&defender_dmg);
        attacker_iface = FbEntity_GetCombatIface(FbEntityRegistry_Find(g_FbEntityRegistry, attacker_id));
        defender_iface = FbEntity_GetCombatIface(FbEntityRegistry_Find(g_FbEntityRegistry, defender_id));
        if (!attacker_iface || !defender_iface)
            return;

        distance = 0;
        FbCombat_CalcDistance(&distance, attacker_id, defender_id);
        attack_changed = 0;
        defense_changed = 0;
        atk_kind = -1;
        range_val = distance;
        FbNetDmg_Init(&attacker_dmg);
        FbNetDmg_Init(&defender_dmg);
        FbAttack_Init(attack);
        FbDefense_Init(defense);
        attacker_iface->FillAttack(attack, attack_index);

        if (fb_is_bit0(attack[10])) {
            defense_changed = 1;
            defender_dmg.values[4] |= 256;
        } else {
            if (attack[35] && (attack[36] <= 0 || attack[36] > 5))
                attack[36] = 1;
            FbAttack_Finalize(attack);
            if (attack[0] == 1)
                defense[0] = 0;
            else
                defense[0] = attack[1];
            defender_iface->FillDefense(defense, defense_index);
            if (!FbCombat_CheckAccuracy(attack, defense, range_val)) {
                defense_changed = 1;
                defender_dmg.values[4] |= 4;
            } else {
                if (!attack[0])
                    Combat_ResolveAttackDamage(&attacker_dmg, &attack_changed, attack, &defender_dmg, &defense_changed, defense, range_val);
                else if (attack[0] == 1)
                    FbCombat_ResolveSupport(&attacker_dmg, &attack_changed, attack, &defender_dmg, &defense_changed, defense);
                atk_kind = attack[1];
            }
        }

        ctx.attacker = attacker_id;
        ctx.defender = defender_id;
        ctx.attack_index = attack_index;
        ctx.defense_index = defense_index;
        ctx.kind = atk_kind;
        if (attack_changed) {
            ctx.side = 0;
            attacker_iface->Apply(&attacker_dmg, &ctx);
        }
        if (defense_changed) {
            ctx.side = 1;
            defender_iface->Apply(&defender_dmg, &ctx);
            if (damage_out && defender_dmg.values[0] < 0)
                *damage_out = FbMath_AbsInt(defender_dmg.values[0]);
            FbCombat_RecordDamageLog(attacker_id, defender_dmg.values[0], 0);
        }
    } else if (FbEntity_IsRemoteControlled(defender_id))
        FbEntity_OnRemoteHit(defender_id);
}

#ifdef __cplusplus
}
#endif
