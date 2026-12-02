// FUN_02078408 - readable. matched: src/arm9/FUN_02078408.c
/* Trigger an event scene if its ID matches, update party notification flags, and log completion. */
#include <psz_game_v6.h>

s32 EventScene_TriggerAndNotify(s32 target_id, s32 start_request)
{
    s32 member_idx;

    if (G6_ENUM_ZERO(g_EventSceneState.event_id >= 0))
        return 0;
    if (target_id != G6_VOL_LOAD_S32(g_EventSceneState.event_id))
        return 0;
    if (g_EventSceneState.scene_flags & 2u)
        return 0;
    g_EventSceneState.scene_flags |= 2u;
    for (member_idx = 0; member_idx < G6_PARTY_MEMBER_COUNT; member_idx++) {
        g_EventPartyFlags[member_idx] &= ~16;
        g_EventPartyFlags[member_idx] &= ~32;
    }
    if (start_request && !StageData_IsEventBlocked(g_FieldDataMgr)) {
        if (StageData_IsEventActive(g_FieldDataMgr) ||
            StageEvent_CheckFlag(g_FieldEventFlagsMgr, 5) ||
            G6_ENUM_BOOL(g_EventSceneState.scene_flags & 32u))
            g_EventSceneState.scene_flags = G6_AS_U16(16u | g_EventSceneState.scene_flags);
        else
            EventScene_StartMode(2);
    }
    if (g_EventSceneState.notify_party) {
        for (member_idx = 0; member_idx < G6_PARTY_MEMBER_COUNT; member_idx++) {
            if (G6_IN_RANGE_U32(PartyMember_GetStatus(member_idx), 1, 1))
                g_EventPartyFlags[member_idx] |= 2;
        }
        EventSave_AppendLog(G6_AS_EVENT_SAVE_MGR(SaveMgr_GetActiveRecord(SaveMgr_GetInstance()))->event_log_slot,
                            g_EventSceneLogRec);
    }
    return 1;
}
