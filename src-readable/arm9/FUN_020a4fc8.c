// FUN_020a4fc8 - readable. matched: src/arm9/FUN_020a4fc8.c
/* Clear BG and OBJ character VRAM ranges via the PictoChat window's embedded canvas resource subobject. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void PictoWindow_ClearVram(PictoWindowResObj *win)
{
    s32 bg_bytes = win->canvas.get_bg_vram_size();
    UiV7_CpuClearFast(UiV7_VramGetBgCharPtr(), bg_bytes);
    s32 obj_bytes = win->canvas.get_obj_vram_size();
    UiV7_CpuClearFast(UiV7_VramGetObjCharPtr(), obj_bytes);
}

#ifdef __cplusplus
}
#endif
