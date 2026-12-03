// FUN_02018444 - readable. matched: src/arm9/FUN_02018444.c
/* Measure multi-line text bounds, apply horizontal/vertical alignment offsets, and draw tagged text. */
#include "psz_sdk_arm_v4.h"

void NNSi_G2dTextCanvasDrawTextAlign(NnsV4G2dTextCanvas *canvas, s32 pos_x, s32 pos_y,
                                     void *tag_cb, u32 align_flags, const void *text, NnsV4G2dTextDir dir)
{
    NnsV4G2dTextSize text_sz = NNSi_V4G2dTextCanvasGetSize(canvas, text);

    if (align_flags & NNS_V4_G2D_TEXT_H_CENTER) {
        s32 delta = -(text_sz.w + 1) / 2;
        pos_x += delta * dir.dx;
        pos_y += delta * dir.dy;
    } else if (align_flags & NNS_V4_G2D_TEXT_H_RIGHT) {
        s32 delta = -text_sz.w;
        pos_x += delta * dir.dx;
        pos_y += delta * dir.dy;
    }
    if (align_flags & NNS_V4_G2D_TEXT_V_CENTER) {
        s32 delta = -(text_sz.h + 1) / 2;
        pos_x += delta * (-dir.dy);
        pos_y += delta * dir.dx;
    } else if (align_flags & NNS_V4_G2D_TEXT_V_BOTTOM) {
        s32 delta = -text_sz.h;
        pos_x += delta * (-dir.dy);
        pos_y += delta * dir.dx;
    }
    NNS_V4_G2dTextCanvasDrawTagged(canvas, pos_x, pos_y, text_sz.w, tag_cb, align_flags, SDK_V4_PTR(text), dir);
}
