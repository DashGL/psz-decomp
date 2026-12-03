// FUN_0209e424 - readable. matched: src/arm9/FUN_0209e424.c
//
// Initializes a stage warp portal object, binds its four trigger channels,
// computes lane destination points from the current zone's map layout, and
// configures either the main warp model or an alternate portal effect.

#include "psz_game_v10.h"

void *StageWarp_Init(G10StageWarpObj *warp, void *spawn_arg)
{
    G10StageTriggerParams model_cfg;
    VecFx32 initial_pos, spawn_pos;
    int delta[2], scale;
    int **lane_pts;
    G10ZoneMapTable *map_tbl;
    G10StageWarpCfg *cfg;
    int kind_idx, warp_kind;

    G10_StageObjBaseInit(warp, spawn_arg, G10_STAGE_TYPE_WARP);
    G10_StageSubInit(&warp->sub_vtable, G10_StageObjGetId(warp));
    warp->vtable = G10_WarpVtableMain;
    warp->sub_vtable = G10_WarpVtableSub;
    {
        u16 rot = warp->angle;

        initial_pos = warp->pos;
        G10_StageModelInit(warp->model_ctrl, &initial_pos, rot);
    }
    warp->cfg = *warp->cfg_ptr;
    G10_StageObjBindTrigger(warp->trig_0, warp->cfg->trig_1, 1, 1);
    G10_StageObjBindTrigger(warp->trig_1, warp->cfg->trig_2, 1, 0);
    G10_StageObjBindTrigger(warp->trig_2, warp->cfg->trig_0, 1, 1);
    G10_StageObjBindTrigger(warp->trig_3, warp->cfg->trig_3, 1, 0);
    warp->flags_324 = 0;
    warp->flags_420 = 0;

    map_tbl = G10_ZoneGetMapTable(G10_StageZoneInfoPtr, G10_ZONE_INFO_CUR_ID(G10_StageZoneInfoPtr));
    if (map_tbl) {
        if (G10_MapLayoutMgrPtr) {
            lane_pts = G10_MapGetLanePoints(G10_MapLayoutMgrPtr);
            if (lane_pts) {
                u32 idx;

                for (idx = 0; idx < 4; idx++) {
                    int lane = (map_tbl->base_lane + idx) & 3;

                    if (G10_MapLaneIsOpen(map_tbl, lane)) {
                        int **cursor = lane_pts;
                        int *pt_a = cursor[idx];
                        int *pt_b;

                        cursor += idx;
                        pt_b = cursor[4];
                        if (pt_a && pt_b) {
                            int dy = pt_b[1] - pt_a[1];
                            int dx = pt_b[0] - pt_a[0];

                            delta[0] = dx;
                            delta[1] = dy;
                            G10_Vec2NormalizeFx(delta);
                            scale = 40960;
                            G10_Vec2ScaleFx(delta, &scale);
                            warp->lane_pts[lane].x = pt_b[0] + delta[0];
                            warp->lane_pts[lane].z = pt_b[1] + delta[1];
                            warp->lane_pts[lane].y = 0;
                        }
                    } else
                        warp->lane_pts[lane] = G10_DefaultOffsetDat;
                }
            }
        }
    }

    cfg = warp->cfg;
    kind_idx = cfg->warp_kind_idx;
    if (kind_idx < 5) {
        warp_kind = G10_WarpKindMap[kind_idx];
        if (warp_kind == G10_WarpTypeConstants[1] || warp_kind == G10_WarpTypeConstants[4]) {
            G10_SCREEN_MGR_FLAG_44(G10_ScreenMgrGetInstance()) = 1;
            G10_WarpMgrSetKind(G10_WarpMgrGetInstance(), G10_WarpKindMap[warp->cfg->warp_kind_idx]);
            G10_WarpMgrSetState(G10_WarpMgrGetInstance(), 0);
            cfg = warp->cfg;
            warp_kind = G10_WarpKindMap[cfg->warp_kind_idx];
            if (warp_kind == G10_WarpTypeConstants[1] || warp_kind == G10_WarpTypeConstants[4]) {
                int model_type = 0;

                if (warp_kind == G10_WarpTypeConstants[1]) {
                    model_type = 23;
                    G10_StageSubSetParam(&warp->sub_vtable, cfg->sub_param);
                } else if (warp_kind == G10_WarpTypeConstants[4]) {
                    model_type = 24;
                    warp->state_val = 5;
                }
                {
                    u16 rot = warp->angle;

                    spawn_pos = warp->pos;
                    G10_StageParamsInit(&model_cfg, &spawn_pos, rot, G10_StageObjGetId(warp), model_type, 4);
                }
                G10_STAGE_PARAM_FLAG_E(model_cfg) = 1;
                G10_StageParamsApply(warp->model_ctrl, model_cfg);
                G10_StageModelLoad(warp->model_ctrl, G10_WarpModelName, 0);
                G10_StageModelRegister(warp->model_ctrl, G10_StageObjGetId(warp));
                warp->warp_timer = 180;
            }
        } else if (warp_kind == G10_WarpTypeConstants[3])
            G10_WarpInitAltPortal(warp->alt_portal, G10_WarpAltNameA);
        else
            G10_WarpInitAltPortal(warp->alt_portal, G10_WarpAltNameB);
    }
    return warp;
}
