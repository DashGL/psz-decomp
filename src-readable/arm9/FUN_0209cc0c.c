// FUN_0209cc0c - readable. matched: src/arm9/FUN_0209cc0c.c
/* Apply an area transition request, update quest area state and field audio, and broadcast transition sync. */
#include <psz_ui_v7.h>

void QuestStage_OnAreaTransition(AreaTransitionReq *req)
{
    StageSync_FlushEvents(StageSync_GetInstance());
    if (req) {
        s32 changed = 0;
        s32 area_key[2];

        TransitionUi_Begin(TransitionUi_GetInstance());
        AreaKey_BuildFromReq(area_key, req, 0);
        RoomState_ApplyAreaKey(g_StageGimmickRoomCtx, area_key, 0);
        if (AreaKey_IsValid(area_key)) {
            QuestAreaMgr_SetArea(g_QuestAreaMgr, req->target_area);
            QuestAreaMgr_ResetStage(g_QuestAreaMgr, 0);
            QuestArea_SetPendingIfUnlocked(req->target_area);
            changed = 1;
        }
        FieldAudio_OnAreaChange(FieldAudio_GetMgr());
        TransitionUi_End(TransitionUi_GetInstance());
        if (changed) {
            u8 sync_pkt[4];

            sync_pkt[0] = 1;
            sync_pkt[1] = 0;
            sync_pkt[2] = 0;
            sync_pkt[3] = 0;
            sync_pkt[2] = 7;
            sync_pkt[3] = 6;
            sync_pkt[0] = 1;
            NetTransport_Send(sync_pkt);
        }
    }
}
