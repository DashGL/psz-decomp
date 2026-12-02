// FUN_020a7580 - readable. matched: src/arm9/FUN_020a7580.c
/* Initialize a 6144-byte drawing canvas, bind its safe pixel plotter, and clear the pixel buffer. */
#include <psz_ui_v3.h>

DrawCanvasObj *DrawCanvas_Ctor(DrawCanvasObj *canvas)
{
    canvas->vtable = g_DrawCanvasVtable;
    crt_clear(canvas->pixels, DRAW_CANVAS_PIXEL_BYTES);
    canvas->default_color = g_DrawCanvasDefaultColor;
    canvas->plot_fn = DrawCanvas_SafePlotPixel;
    MI_CpuFill8(canvas->pixels, 0, DRAW_CANVAS_PIXEL_BYTES);
    return canvas;
}
