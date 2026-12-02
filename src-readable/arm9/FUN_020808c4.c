// FUN_020808c4 - readable. matched: src/arm9/FUN_020808c4.c
/* Request an async stage overlay resource load whenever the target resource ID changes. */
#include <psz_gameplay_v5.h>

void StageOverlayRes_RequestLoad(StageOverlayRes *res, s8 slot_tag, u8 *desc_bytes, s32 disp_mode)
{
    char path_buf[OVERLAY_RES_PATH_SIZE];
    u8 next_res_id;

    res->slot_tag = slot_tag;
    res->ready_flag = 0;
    next_res_id = desc_bytes[1];
    if (next_res_id != res->active_res_id) {
        StageOverlayRes_Unload(res);
        res->active_res_id = OVERLAY_RES_ID_NONE;
        OS_SNPrintf(path_buf, OVERLAY_RES_PATH_SIZE, g_StageOverlayPathFmt, next_res_id);
        res->load_handle = FileSys_LoadOverlayAsync(path_buf, StageOverlayRes_OnLoaded, res, OVERLAY_RES_ALIGN);
        if (res->load_handle) {
            res->loading_flag = 1;
            res->active_res_id = next_res_id;
        }
    }
    res->display_mode = (next_res_id == 0) ? 0 : GP5_AS_S8(disp_mode);
    res->param_b = desc_bytes[3];
    res->param_a = desc_bytes[2];
}
