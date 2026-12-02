// FUN_020a10c8 - readable. matched: src/arm9/FUN_020a10c8.c
/* Record the maximum negative HP delta taken by the local player into play records. */
#include <psz_hud_sys.h>

void PlayRecord_RecordMaxDamage(int player_id, int delta, u32 stat_slot)
{
    if (delta < 0 && player_id == LocalPlayer_GetId(g_LocalPlayerInfo)) {
        PlayRecordBlock *record_blk = PlayRecord_GetBlock(SaveMgr_GetActiveHost(SaveMgr_GetInstance()));
        PlayRecord_UpdateMaxStat(&record_blk->stats, -delta, stat_slot);
    }
}
