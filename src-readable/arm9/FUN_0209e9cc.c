// FUN_0209e9cc - readable. matched: src/arm9/FUN_0209e9cc.c
/* Dispatch stage camera-zone events (0..3) based on the configured category's mapped camera type. */
#include <psz_ui_v7.h>

void StageCameraObj_HandleEvent(StageCameraZoneObj *zone, s32 event_id)
{
    s32 cat_idx;
    s32 mapped_id;

    if (event_id == 0) {
        cat_idx = zone->config->category;
        if (cat_idx < STAGE_CAM_CAT_MAX) {
            mapped_id = g_StageCamCatMap[cat_idx];
            if (mapped_id == g_StageCamSpecialIds[1] || mapped_id == g_StageCamSpecialIds[4]) {
                StageCamUi_SetActive(StageCamUi_GetInstance(), 1);
                zone->active_param = 0;
                StageCamUi_SetMode(StageCamUi_GetInstance(), zone->active_param);
            }
        }
    } else if (event_id == 1) {
        cat_idx = zone->config->category;
        if (cat_idx < STAGE_CAM_CAT_MAX) {
            mapped_id = g_StageCamCatMap[cat_idx];
            if (mapped_id == g_StageCamSpecialIds[1] || mapped_id == g_StageCamSpecialIds[4])
                StageCamUi_SetActive(StageCamUi_GetInstance(), 0);
            else if (g_StageCamCtrlUnk)
                StageCamCtrl_RequestZoom(g_StageCamCtrlUnk, 1, STAGE_CAM_ZOOM_DEFAULT);
        }
    } else if (event_id == 2) {
        cat_idx = zone->config->category;
        if (cat_idx < STAGE_CAM_CAT_MAX) {
            mapped_id = g_StageCamCatMap[cat_idx];
            if (mapped_id != g_StageCamSpecialIds[1] && mapped_id != g_StageCamSpecialIds[4])
                zone->zone_flags |= 1;
        }
    } else if (event_id == 3) {
        cat_idx = zone->config->category;
        if (cat_idx < STAGE_CAM_CAT_MAX) {
            mapped_id = g_StageCamCatMap[cat_idx];
            if (mapped_id != g_StageCamSpecialIds[1] && mapped_id != g_StageCamSpecialIds[4] && g_StageCamCtrlUnk)
                StageCamCtrl_RequestZoom(g_StageCamCtrlUnk, 1, STAGE_CAM_ZOOM_DEFAULT);
        }
    }
}
