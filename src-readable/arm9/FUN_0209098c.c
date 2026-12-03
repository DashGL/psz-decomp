// FUN_0209098c - readable. matched: src/arm9/FUN_0209098c.c
/* Release the four stage HUD archive handles, destroy sub-panels, and clear its BG/OBJ VRAM buffers. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

StageHudResCtrl *StageHudRes_Dtor(StageHudResCtrl *res)
{
    for (s32 slot_idx = 0; slot_idx < STAGE_HUD_ARCHIVE_SLOTS; slot_idx++) {
        if (res->archive_handles[slot_idx] != STAGE_HUD_ARC_EMPTY)
            ArcMgr_ReleaseHandle(ArcMgr_GetInstance(), &res->archive_handles[slot_idx]);
    }
    if (res->sub_panel) {
        if (res->sub_panel) {
            delete res->sub_panel;
            res->sub_panel = 0;
        }
    }
    ArcMgr_FlushGroup(ArcMgr_GetInstance(), 2);
    if (res->vram_res) {
        u32 clear_bytes = UIV7_VOLATILE_U32(res->vram_res->meta->bg_clear_size);
        UiV7_CpuClearFast(UiV7_VramGetBgCharPtr(), clear_bytes);
        clear_bytes = UIV7_VOLATILE_U32(res->vram_res->meta->obj_clear_size);
        UiV7_CpuClearFast(UiV7_VramGetObjCharPtr(), clear_bytes);
        if (res->vram_res) {
            delete res->vram_res;
            res->vram_res = 0;
        }
    }
    return res;
}

#ifdef __cplusplus
}
#endif
