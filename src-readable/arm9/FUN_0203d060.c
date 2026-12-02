// FUN_0203d060 - readable. matched: src/arm9/FUN_0203d060.c
/* Consume a technique disk, record the learned level on actor and active save, and broadcast net sync. */
#include <psz_stage_v4.h>

s32 PlayerActor_UseTechDisk(PlayerActorV4 *actor, const PlayerItemRecord16V4 *disk_rec)
{
    PlayerItemRecord16V4 item = *disk_rec;
    if (CharStat_LearnTechV4(&actor->sub_vtable, &item) == 1 && UiConsumable_TryConsumeV4(&item, 1)) {
        u32 tech_idx = item.bytes[2];
        s32 tech_lvl = STAGE_V4_EXTRACT_TECH_LEVEL(item.words[1]);
        PlayerSaveDataV4 *save;
        actor->tech_levels[tech_idx] = tech_lvl;
        save = SaveMgr_GetActiveSaveV4(SaveMgr_GetInstanceV4());
        save->tech_levels[tech_idx] = STAGE_V4_U8(tech_lvl);
        NetSync_SendCompactStateV4(actor->net_sync_ctx, actor->actor_id, tech_idx, STAGE_V4_U8(tech_lvl));
        return 1;
    }
    return 0;
}
