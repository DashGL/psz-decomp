// FUN_0203f214 - readable. matched: src/arm9/FUN_0203f214.c
// Constructs PlayerManager: initializes 4 player slots, allocates model/tex buffers, opens player_model.zarc, pb_param_data.rel, and 99_always.narc.

#include <psz_player.h>

extern void *g_TaskRootParent;
extern void *g_PlayerManagerVtable[];
extern u32 g_PlayerManagerTaskName;
extern void *g_PlayerAnimWorkBufs[];
extern char g_GameConfig[];
extern const char g_PlayerModelZarcPath[];
extern const char g_PlayerPBParamRelPath[];
extern const char *g_PlayerAnimMountNames[];
extern const char g_PlayerAlwaysNarcPath[];
extern void *g_ResMgr;

PlayerManager *PlayerManager_Ctor(PlayerManager *mgr, int enable_wifi_heap) {
    int i;
    int j;
    PlayerAppearance *app;
    PlayerAppearance *app_end;
    void *obj;

    Task_Ctor(mgr, g_TaskRootParent);
    mgr->vtable = g_PlayerManagerVtable;
    mgr->anim_loading_flag = 0;
    mgr->frame_counter = 0;
    app = &mgr->appearances[0];
    app_end = &mgr->appearances[PLAYER_SLOT_COUNT];
    do {
        PSZ_Str16_Init(app->name_str);
        PSZ_Str16_Init(app->sub_str);
        app++;
    } while (app < app_end);
    mgr->player_model_zarc = 0;
    PSZ_ZeroMem(mgr->pb_narc_slots, sizeof(mgr->pb_narc_slots));
    PSZ_ZeroMem(mgr->pb_kinds, sizeof(mgr->pb_kinds));
    mgr->pb_param_table = 0;
    mgr->task_name = g_PlayerManagerTaskName;
    {
        int k;
        for (k = 0; k < PLAYER_SLOT_COUNT; k++) {
            mgr->slot_bufs[k].mdl_buf = 0;
            mgr->slot_bufs[k].tex_buf = 0;
            mgr->slot_bufs[k].mdl_size = 0;
            mgr->slot_bufs[k].tex_size = 0;
            mgr->tex_zarc_slots[k] = 0;
            mgr->anim_narc_slots[k] = 0;
            g_PlayerAnimWorkBufs[k] = 0;
            mgr->slot_handles[k].mdl_id = PLAYER_HANDLE_NONE;
            mgr->slot_handles[k].tex_id = PLAYER_HANDLE_NONE;
            for (j = 0; j < PLAYER_ANIM_COUNT; j++) {
                mgr->slot_bufs[k].anim_bufs[j] = 0;
                mgr->slot_handles[k].anim_ids[j] = PLAYER_HANDLE_NONE;
            }
            mgr->slot_anim_loaded[k] = 0;
            mgr->slot_pb_loaded[k] = 0;
            mgr->pb_narc_slots[k] = 0;
            mgr->pb_kinds[k] = 0;
            mgr->pb_bufs[k].mdl_buf = 0;
            mgr->pb_bufs[k].anim2_buf = 0;
            mgr->pb_bufs[k].anim1_buf = 0;
            mgr->pb_handles[k].mdl_id = PLAYER_HANDLE_NONE;
            mgr->pb_handles[k].anim2_id = PLAYER_HANDLE_NONE;
            mgr->pb_handles[k].anim1_id = PLAYER_HANDLE_NONE;
            mgr->pa_tables[k] = 0;
            mgr->mdl_heap_flag[k] = 0;
            mgr->tex_heap_flag[k] = 0;
        }
    }
    mgr->always_narc = 0;
    for (i = 0; i < PLAYER_ALWAYS_ANIM_COUNT; i++) {
        mgr->always_anim_bufs[i] = 0;
        mgr->always_anim_handles[i] = 0;
    }
    if (GameConfig_IsWifiEnabled(g_GameConfig) && enable_wifi_heap)
        mgr->wifi_mode = 1;
    else
        mgr->wifi_mode = 0;
    for (i = 0; i < PLAYER_SLOT_COUNT; i++) {
        if (mgr->wifi_mode == 1) {
            obj = WifiHeap_Alloc(PLAYER_WIFI_HEAP_ID, PLAYER_MDL_DEFAULT_CAP, PLAYER_BUF_ALIGN);
            mgr->slot_bufs[i].mdl_buf = obj;
            if (mgr->slot_bufs[i].mdl_buf)
                mgr->mdl_heap_flag[i] = 1;
            mgr->slot_bufs[i].tex_buf = psz_alloc_array_aligned(PLAYER_TEX_DEFAULT_CAP, PLAYER_BUF_ALIGN);
            if (mgr->slot_bufs[i].tex_buf)
                mgr->tex_heap_flag[i] = 1;
        }
        if (!mgr->slot_bufs[i].mdl_buf) {
            mgr->slot_bufs[i].mdl_buf = psz_alloc_array_aligned(PLAYER_MDL_DEFAULT_CAP, PLAYER_BUF_ALIGN);
            if (mgr->slot_bufs[i].mdl_buf)
                mgr->mdl_heap_flag[i] = 0;
        }
        if (!mgr->slot_bufs[i].tex_buf) {
            mgr->slot_bufs[i].tex_buf = psz_alloc_array_aligned(PLAYER_TEX_DEFAULT_CAP, PLAYER_BUF_ALIGN);
            if (mgr->slot_bufs[i].tex_buf)
                mgr->tex_heap_flag[i] = 0;
        }
    }
    obj = psz_new(sizeof(*mgr->player_model_zarc));
    if (obj)
        obj = ZARC_Open(obj, g_PlayerModelZarcPath);
    mgr->player_model_zarc = obj;
    mgr->pb_param_raw = psz_alloc_array_aligned(File_GetSize(g_PlayerPBParamRelPath), PLAYER_BUF_ALIGN);
    File_WaitAsync();
    File_ReadToBuf(g_PlayerPBParamRelPath, mgr->pb_param_raw);
    mgr->pb_param_table = Rel_ResolveTable(mgr->pb_param_raw);
    for (i = 0; i < PLAYER_SLOT_COUNT; i++) {
        obj = psz_new(sizeof(*mgr->anim_narc_slots[i]));
        if (obj)
            obj = NARC_Ctor(obj, g_PlayerAnimMountNames[i], 0);
        mgr->anim_narc_slots[i] = obj;
    }
    obj = psz_new(sizeof(*mgr->always_narc));
    if (obj)
        obj = NARC_Ctor(obj, g_PlayerAlwaysNarcPath, 0);
    mgr->always_narc = obj;
    if (mgr->always_narc) {
        void *res_mgr;
        NARC_LoadSync(mgr->always_narc, g_PlayerAlwaysNarcPath, 0);
        for (i = 0; i < PLAYER_ALWAYS_ANIM_COUNT; i++)
            mgr->always_anim_bufs[i] = NARC_GetFileByIndex(mgr->always_narc, i);
        res_mgr = g_ResMgr;
        if (res_mgr) {
            for (i = 0; i < PLAYER_ALWAYS_ANIM_COUNT; i++) {
                if (mgr->always_anim_bufs[i])
                    mgr->always_anim_handles[i] = ResMgr_RegisterAnim(res_mgr, mgr->always_anim_bufs[i], 0, 0);
            }
        }
    }
    return mgr;
}
