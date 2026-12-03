// FUN_0203e228 - readable. matched: src/arm9/FUN_0203e228.c
/* Add experience points up to the level-100 cap, level up while above threshold, refill HP/PP, and send level-up sync. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

u32 Player_AwardExperience(G9PlayerStatActor *actor, u32 exp_gain)
{
    G9SaveStatRecord *stat_rec = G9_SAVE_STAT_RECORD(G9SaveMgr_GetActiveSlot(G9SaveMgr_GetInstance()));
    u32 new_level;
    stat_rec->total_exp += exp_gain;
    if (stat_rec->total_exp > G9_MAX_TOTAL_EXP)
        stat_rec->total_exp = G9_MAX_TOTAL_EXP;
    new_level = 0;
    while (stat_rec->total_exp >= stat_rec->next_level_exp) {
        if (stat_rec->level >= G9_MAX_PLAYER_LEVEL)
            break;
        stat_rec->level++;
        actor->RecalcStats();
        actor->current_hp = stat_rec->max_hp;
        actor->current_pp = stat_rec->max_pp;
        new_level = stat_rec->level;
    }
    if (new_level)
        G9NetSync_SendLevelUp(actor->net_sync_ctx, actor->actor_id, stat_rec->level, 0, G9_NET_EVENT_LEVEL_UP);
    return new_level;
}

#ifdef __cplusplus
}
#endif
