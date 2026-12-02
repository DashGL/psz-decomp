// FUN_0209ccd4 - readable. matched: src/arm9/FUN_0209ccd4.c
/* Validate a stage warp gate destination and trigger the route transition, audio cue, and session reset. */
#include <psz_ui_v5.h>

void StageWarpGate_ExecuteTransition(StageWarpGate *gate)
{
    WarpDestDesc dest;
    s32 coord_key, use_fade;

    StageWarpGate_BuildDestination(&dest, &gate->dest_src, gate->override_mode);
    if (WarpMgr_ValidateDest(&dest)) {
        WarpMgr_ActivateWarp(WarpMgr_GetInstance(), dest.warp_id, 1);
        use_fade = 1;
        if (gate->gate_flags & WARP_GATE_FLAG_NO_FADE)
            use_fade = 0;
        QuestMgr_RequestRoute(QuestMgr_GetInstance(), dest.route_id, 1, use_fade, 1);
        QuestCoord_Set(&coord_key, 1, 0, 0);
        QuestMgr_SetPendingCoord(QuestMgr_GetInstance(), &coord_key);
        StageTransition_SyncState();
        if (FieldRoute_IsActive(g_FieldRouteCfg) && (gate->gate_flags & WARP_GATE_FLAG_NOTIFY))
            StageAudio_PlayEvent(g_StageAudioCtrlRef, WARP_GATE_AUDIO_EVENT_ID);
        FieldSession_ResetFlags();
    }
}
