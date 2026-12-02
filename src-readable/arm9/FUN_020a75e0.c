// FUN_020a75e0 - readable. matched: src/arm9/FUN_020a75e0.c
/* Rasterize a fixed-point line between two canvas endpoints using the active pixel callback. */
#include <psz_ui_v6.h>

void PictoCanvas_DrawLine(PictoCanvasObj *canvas, s32 start_x, s32 start_y, s32 end_x, s32 end_y, PictoPixelFn pixel_cb)
{
    s32 delta_y;
    s32 delta_x;

    if (pixel_cb)
        canvas->pixel_cb = pixel_cb;
    delta_y = end_y - start_y;
    delta_x = end_x - start_x;
    if (delta_y == 0 && delta_x == 0) {
        canvas->pixel_cb(canvas, start_x, start_y);
        return;
    }
    {
        s32 abs_y = delta_y >= 0 ? delta_y : -delta_y;
        s32 abs_x = delta_x >= 0 ? delta_x : -delta_x;
        s32 fixed_pos;
        s32 step_idx;

        if (abs_x >= abs_y) {
            s32 dir_step = delta_x >= 0 ? 1 : -1;
            s32 slope;
            fixed_pos = start_y << 12;
            slope = (delta_y << 12) / abs_x;
            for (step_idx = 0; step_idx <= abs_x; step_idx++) {
                canvas->pixel_cb(canvas, start_x, fixed_pos >> 12);
                start_x += dir_step;
                fixed_pos += slope;
            }
        } else {
            s32 dir_step = delta_y >= 0 ? 1 : -1;
            s32 slope;
            fixed_pos = start_x << 12;
            slope = (delta_x << 12) / abs_y;
            for (step_idx = 0; step_idx <= abs_y; step_idx++) {
                canvas->pixel_cb(canvas, fixed_pos >> 12, start_y);
                fixed_pos += slope;
                start_y += dir_step;
            }
        }
    }
}
