// FUN_0204ee04 - readable. matched: src/arm9/FUN_0204ee04.c
/* Calculate HP/PP recovery from a consumable item for a player or NPC actor and send a heal network message if needed. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void Item_ApplyHealToActor(s32 slot_idx, G9ItemKey4 *item_key)
{
    G9HealNetMsg heal_msg;
    G9ItemKey4 key_copy = *item_key;
    void *item_spec = G9ItemDB_GetConsumableSpec(&key_copy);
    if (!item_spec)
        return;
    s32 max_hp, hp_gain, cur_hp, cur_pp, max_pp, pp_gain;
    G9HealTargetActor *actor = G9_AS_HEAL_TARGET(G9Actor_FindById(G9_AS_U32(slot_idx)));
    if (!actor || G9Actor_HasActiveBuff(actor))
        return;
    max_hp = 0;
    hp_gain = 0;
    cur_hp = 0;
    cur_pp = 0;
    max_pp = 0;
    pp_gain = 0;
    if (g9_is_player_actor(actor)) {
        G9HealActorCurStats *cur_st = &actor->cur_stats;
        G9HealActorMaxStats *max_st = &actor->max_stats;
        max_hp = max_st->max_hp;
        hp_gain = G9_AS_S16(G9HealItem_CalcHpGain(item_spec, max_hp));
        max_pp = max_st->max_pp;
        cur_hp = cur_st->cur_hp;
        pp_gain = G9_AS_S16(G9HealItem_CalcPpGain(item_spec, max_pp));
        cur_pp = cur_st->cur_pp;
    } else if (g9_is_npc_actor(actor)) {
        G9HealActorCurStats *cur_st = &actor->cur_stats;
        G9HealActorMaxStats *max_st = &actor->max_stats;
        max_hp = max_st->max_hp;
        hp_gain = G9_AS_S16(G9HealItem_CalcHpGain(item_spec, max_hp));
        max_pp = max_st->max_pp;
        cur_hp = cur_st->cur_hp;
        pp_gain = G9_AS_S16(G9HealItem_CalcPpGain(item_spec, max_pp));
        cur_pp = cur_st->cur_pp;
    }
    if ((hp_gain > 0 && cur_hp < max_hp) || (pp_gain > 0 && cur_pp < max_pp)) {
        G9HealMsg_Init(&heal_msg);
        heal_msg.slot = G9_AS_U8(slot_idx);
        heal_msg.reserved_05 = 0;
        heal_msg.hp_gain = G9_AS_S16(hp_gain);
        heal_msg.pp_gain = G9_AS_S16(pp_gain);
        G9NetMsg_SendHeal(&heal_msg);
    }
}

#ifdef __cplusplus
}
#endif
