// FUN_020a58a4 - readable. matched: src/arm9/FUN_020a58a4.c
/* Run the deleting destructor for the PictoChat drawing UI, saving canvas state and freeing the UI object. */
#include <psz_ui_v7.h>

PictoDrawUi *PictoDrawUi_Delete(PictoDrawUi *ui)
{
    PictoSavedCanvas *target_canvas;
    s32 draw_mode;

    ui->vtable = g_PictoDrawMainVtable;
    ui->sub_vtable = g_PictoDrawSubVtable;
    if (ui->overlay_obj)
        PictoOverlay_Close(ui->overlay_obj);
    if (UIV7_ENUM_BIT(ui->draw_flags, 4))
        g_PictoEraserActive = 0;
    else
        g_PictoEraserActive = 1;
    g_PictoDrawGlobals.last_brush = PictoDrawUi_GetBrushState(ui);
    draw_mode = ui->ui_mode;
    if (draw_mode == 0) {
        if (g_PictoDrawGlobals.shared_canvas) {
            PictoCanvas_CopyOut(g_PictoDrawGlobals.shared_canvas, ui->canvas_pixels);
            g_PictoDrawGlobals.shared_canvas->brush_state = g_PictoDrawGlobals.last_brush;
        }
    } else if (draw_mode == 1 || draw_mode == 3) {
        target_canvas = PictoDrawUi_GetTargetCanvas(ui);
        if (target_canvas) {
            PictoCanvas_CopyOut(target_canvas, ui->canvas_pixels);
            target_canvas->brush_state = PictoDrawUi_GetBrushState(ui);
        }
    }
    if (ui->scratch_buf)
        UiHeap_FreeArray(ui->scratch_buf);
    g_PictoDrawGlobals.active_flag = 0;
    PictoCanvas_NoopDtor(ui->canvas_obj);
    PictoUiBase_Dtor(ui);
    UiHeap_Free(ui);
    return ui;
}
