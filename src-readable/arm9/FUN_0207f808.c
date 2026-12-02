// FUN_0207f808 - readable. matched: src/arm9/FUN_0207f808.c
/* Compute max-HP-scaled status DoT damage for an enemy or player, leaving at least 1 HP. */
#include <psz_gameplay_v5.h>

s32 StatusDamage_CalcScaledDot(s32 *actor_id_ptr, s32 status_kind, s32 status_level)
{
    fx32 rate_fx;
    s32 max_hp, cur_hp;
    s32 damage;

    if (status_level <= 0 || status_level > STATUS_DOT_MAX_LEVEL)
        return 0;
    rate_fx = g_StatusDotRateTable[status_kind][status_level - 1];
    max_hp = 0;
    cur_hp = 0;
    if (FieldActor_IsEnemyId(*actor_id_ptr)) {
        FieldEnemyActor *enemy = FieldActorEntry_AsEnemy(FieldActorTable_GetEntry(g_FieldActorTable, *actor_id_ptr));
        if (enemy) {
            max_hp = enemy->max_hp;
            cur_hp = enemy->cur_hp;
        }
    } else if (FieldActor_IsPlayerId(*actor_id_ptr)) {
        PlayerActor *player = FieldActorEntry_AsPlayer(FieldActorTable_GetEntry(g_FieldActorTable, *actor_id_ptr));
        if (player) {
            max_hp = player->live_stats[6];
            cur_hp = player->cur_hp;
        }
    }
    damage = GP5_FX32_MUL(max_hp, rate_fx);
    if (cur_hp - damage <= 0)
        damage = cur_hp - 1;
    if (damage < 0)
        damage = 0;
    return damage;
}
