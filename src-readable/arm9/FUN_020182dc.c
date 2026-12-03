// FUN_020182dc - readable. matched: src/arm9/FUN_020182dc.c
/* Draw multi-line text line by line along direction dir with per-line horizontal alignment. */
#include "psz_sdk_arm_v4.h"

void NNSi_G2dTextCanvasDrawTaggedText(NnsV4G2dTextCanvas *canvas, s32 origin_x, s32 origin_y,
                                      s32 area_w, void *color_arg, u32 align_flags,
                                      void *text, NnsV4G2dTextDir dir)
{
    s32 line_x, line_y, adv_x, adv_y;
    void *cursor;
    s32 line_step = canvas->v_space + NNS_V4_G2D_FONT_LINEFEED(canvas->font);
    s32 step_x = line_step * (-dir.dy);
    s32 step_y = line_step * dir.dx;

    cursor = text;
    if (!cursor)
        return;
    adv_x = 0;
    s32 is_right = align_flags & NNS_V4_G2D_TEXT_LINE_RIGHT;
    s32 is_center = align_flags & NNS_V4_G2D_TEXT_LINE_CENTER;
    adv_y = adv_x;
    do {
        line_x = origin_x + adv_x;
        line_y = origin_y + adv_y;
        if (is_right) {
            s32 pad = area_w - NNS_V4_G2dFontCalcLineWidth(canvas->font, canvas->h_space, cursor, 0);
            line_x += pad * dir.dx;
            line_y += pad * dir.dy;
        } else if (is_center) {
            s32 line_w = NNS_V4_G2dFontCalcLineWidth(canvas->font, canvas->h_space, cursor, 0);
            s32 pad = ((area_w + 1) / 2) - ((line_w + 1) / 2);
            line_x += pad * dir.dx;
            line_y += pad * dir.dy;
        }
        NNSi_G2dTextCanvasDrawStringLine(canvas, line_x, line_y, color_arg, cursor, &cursor, dir);
        adv_x += step_x;
        adv_y += step_y;
    } while (cursor);
}
