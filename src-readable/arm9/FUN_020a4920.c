// FUN_020a4920 - readable. matched: src/arm9/FUN_020a4920.c
/* Construct the PictoChat canvas resource object and initialize it with its default resource descriptor. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

PictoCanvasResObj *PictoCanvasRes_Ctor(PictoCanvasResObj *canvas)
{
    PictoCanvasBase_Ctor(canvas);
    *UIV7_AS_PTR(void *, canvas) = &g_PictoCanvasVtable;
    canvas->init_canvas(g_PictoCanvasResName, 7, 3, 5);
    return canvas;
}

#ifdef __cplusplus
}
#endif
