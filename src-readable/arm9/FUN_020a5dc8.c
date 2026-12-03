// FUN_020a5dc8 - readable. matched: src/arm9/FUN_020a5dc8.c
/* Sample stylus touch coordinates on the PictoChat canvas, draw the stroke segment, and play pen/eraser SE. */
#include <psz_ui_v7.h>

void PictoDrawUi_HandleTouchStroke(PictoDrawUi *ui, PictoStrokeFn stroke_fn)
{
    u16 touch_x = 0;
    u16 touch_y = 0;

    if (Touch_ReadStylusPos(&touch_x, &touch_y)) {
        if (!ui->stroke_active) {
            ui->prev_touch_x = touch_x;
            ui->prev_touch_y = touch_y;
        }
        {
            s32 cur_x = touch_x / 2;
            s32 cur_y = (UIV7_TO_S32(touch_y) - PICTO_STROKE_Y_OFFSET) / 2;
            s32 prev_x = ui->prev_touch_x / 2;
            s32 prev_y = (UIV7_TO_S32(ui->prev_touch_y) - PICTO_STROKE_Y_OFFSET) / 2;
            s32 delta_x = cur_x - prev_x;
            s32 delta_y = cur_y - prev_y;
            s32 dist_sq = delta_x * delta_x + delta_y * delta_y;
            s32 is_eraser = (stroke_fn == PictoStroke_Eraser);

            if (is_eraser && dist_sq > PICTO_STROKE_FAST_DIST_SQ)
                stroke_fn = PictoStroke_EraserFast;
            PictoCanvas_DrawSegment(ui->canvas_obj, cur_x, cur_y, prev_x, prev_y, stroke_fn);
            if (UIV7_PICTO_IN_BOUNDS(cur_x, cur_y)) {
                if (!ui->stroke_active)
                    Sound_PlaySe(0, is_eraser ? 14 : 12, 0, 0, -1);
                else if (dist_sq > PICTO_STROKE_SE_DIST_SQ)
                    Sound_PlaySeLoop(0, is_eraser ? 15 : 13, 0, 0, -1);
            }
            ui->prev_touch_x = touch_x;
            ui->prev_touch_y = touch_y;
            if (!ui->stroke_active || dist_sq > 0)
                PictoDrawUi_CommitCanvas(ui);
            ui->stroke_active = 1;
        }
    } else {
        ui->stroke_active = 0;
        ui->stroke_dirty = 0;
    }
}
