// FUN_0203e2b0 - readable. matched: src/arm9/FUN_0203e2b0.c
/* Recalculate player stats from the active save, clamp HP/PP to new maxima, and sync HP if max changed. */
#include <psz_stage_v4.h>

void PlayerActor_RecalcStatsAndClamp(PlayerActorV4 *actor)
{
    u32 prev_max_hp = actor->max_hp;
    PlayerSaveDataV4 *save = SaveMgr_GetActiveSaveV4(SaveMgr_GetInstanceV4());
    PlayerStats_CopyBlockV4(actor->stat_copy_buf, save->stat_block);
    CharStat_RecalcTotalsV4(&actor->sub_vtable);
    PlayerStats_CopyBlockV4(save->stat_block, actor->stat_copy_buf);
    if (actor->cur_hp > actor->max_hp)
        actor->cur_hp = actor->max_hp;
    if (actor->cur_pp > actor->max_pp)
        actor->cur_pp = actor->max_pp;
    if (prev_max_hp != actor->max_hp)
        PlayerActor_SyncHpPacketV4(actor);
}
