// FUN_020af55c - readable. matched: src/arm9/FUN_020af55c.c
/* Reset UI background layers, clear both main and sub screen buffers, and request a sprite manager refresh. */
#include <psz_ui_v5.h>

void UiScreenBuffer_ClearAndRefresh(UiScreenBufferMgr *mgr)
{
    u32 byte_len;
    void *screen_buf;

    UiScreen_SetupBgLayers(0, 1, 0, 1, 0);
    byte_len = mgr->layout_info->main_buf_bytes;
    screen_buf = GxBg_GetMainScreenPtr();
    Ui_CpuClearFast(screen_buf, byte_len);
    byte_len = mgr->layout_info->sub_buf_bytes;
    screen_buf = GxBg_GetSubScreenPtr();
    Ui_CpuClearFast(screen_buf, byte_len);
    SpriteMgr_SetRefreshFlag(SpriteMgr_GetInstance(), 1);
}
