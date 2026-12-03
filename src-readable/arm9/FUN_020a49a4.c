// FUN_020a49a4 - readable. matched: src/arm9/FUN_020a49a4.c
/* Clear BG and OBJ character VRAM ranges using the PictoChat canvas resource's virtual size queries. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

void PictoCanvasRes_ClearVram(PictoCanvasResObj *canvas)
{
    s32 bg_bytes = canvas->get_bg_vram_size();
    UiV7_CpuClearFast(UiV7_VramGetBgCharPtr(), bg_bytes);
    s32 obj_bytes = canvas->get_obj_vram_size();
    UiV7_CpuClearFast(UiV7_VramGetObjCharPtr(), obj_bytes);
}

#ifdef __cplusplus
}
#endif
