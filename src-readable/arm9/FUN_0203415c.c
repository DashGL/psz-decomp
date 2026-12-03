// FUN_0203415c - readable. matched: src/arm9/FUN_0203415c.c
/* Construct the scene/camera manager, clear camera and auxiliary slot tables, and allocate bitmask-selected cameras 0..8. */
#define G9_IMPORT_W1_W4_CALLS
#include "psz_game_v9.h"

void *SceneMgr_Ctor(G9SceneMgrObj *mgr, G9SceneInitCfg *cfg)
{
    s32 slot_idx;
    void *cam;
    G9SceneMgr_InitBase(mgr, cfg->init_a, cfg->init_b, cfg->init_c);
    mgr->vtable = g_G9SceneCamMgrVtable;
    mgr->field_1c = 0;
    mgr->state_flags = 0;
    mgr->cfg = *cfg;
    mgr->active_cam = cfg->default_cam;
    mgr->field_68 = 0;
    mgr->field_6c = 0;
    mgr->field_70 = 0;
    mgr->field_74 = 0;
    mgr->field_78 = ~0u;
    mgr->field_7c = ~0u;
    mgr->flag_b4 = 0;
    mgr->flag_b5 = 0;
    mgr->field_b6 = 0;
    G9SceneSub_Init(mgr->sub_ctx);
    mgr->field_20 = 0;
    for (slot_idx = 0; slot_idx < G9_SCENE_CAM_SLOTS; slot_idx++)
        mgr->cameras[slot_idx] = 0;
    for (slot_idx = 0; slot_idx < G9_SCENE_AUX_SLOTS; slot_idx++)
        mgr->aux_slots[slot_idx] = 0;
    G9SceneMgr_ResetTables(mgr);
    for (slot_idx = 0; slot_idx < G9_SCENE_CAM_SLOTS; slot_idx++) {
        if ((cfg->cam_mask & (1u << slot_idx)) || cfg->default_cam == slot_idx) {
            switch (slot_idx) {
            case 0:
                cam = psz_new(136);
                if (cam) cam = OrbitCamera_CtorB(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            case 1:
                cam = psz_new(168);
                if (cam) cam = G9CamCtrl1_Ctor(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            case 2:
                cam = psz_new(144);
                if (cam) cam = G9CamCtrl2_Ctor(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            case 3:
                cam = psz_new(200);
                if (cam) cam = G9CamCtrl3_Ctor(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            case 4:
                cam = psz_new(156);
                if (cam) cam = G9CamCtrl4_Ctor(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            case 5:
                cam = psz_new(380);
                if (cam) cam = G9CamCtrl5_Ctor(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            case 6:
                cam = psz_new(180);
                if (cam) cam = G9CamCtrl6_Ctor(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            case 7:
                cam = psz_new(200);
                if (cam) cam = G9CamCtrl7_Ctor(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            case 8:
                cam = psz_new(152);
                if (cam) cam = G9CamCtrl8_Ctor(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            default:
                cam = psz_new(136);
                if (cam) cam = OrbitCamera_CtorB(cam);
                mgr->cameras[slot_idx] = cam;
                break;
            }
        }
    }
    mgr->state_flags |= 1;
    return mgr;
}
