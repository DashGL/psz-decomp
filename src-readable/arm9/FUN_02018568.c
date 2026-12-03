// FUN_02018568 - readable. matched: src/arm9/FUN_02018568.c
/* Adjust origin for vertical center or bottom alignment, then draw tagged text along direction dir. */
#include "psz_sdk_arm_v4.h"

void NNSi_G2dTextCanvasDrawAlignedText(NnsV4G2dTextCanvas *canvas, s32 pos_x, s32 pos_y,
                                       s32 area_width, s32 area_height, void *tag_cb,
                                       u32 align_flags, const void *text, NnsV4G2dTextDir dir)
{
    if (align_flags & NNS_V4_G2D_TEXT_ALIGN_RIGHT) {
        s32 text_span = NNS_V4_G2dFontCalcStringWidth(canvas->font, canvas->v_space, text);
        s32 offset = area_height - text_span;
        pos_x += offset * (-dir.dy);
        pos_y += offset * dir.dx;
    } else if (align_flags & NNS_V4_G2D_TEXT_ALIGN_CENTER) {
        s32 text_span = NNS_V4_G2dFontCalcStringWidth(canvas->font, canvas->v_space, text);
        s32 offset = ((area_height + 1) / 2) - ((text_span + 1) / 2);
        pos_x += offset * (-dir.dy);
        pos_y += offset * dir.dx;
    }
    NNS_V4_G2dTextCanvasDrawTagged(canvas, pos_x, pos_y, area_width, tag_cb, align_flags, SDK_V4_PTR(text), dir);
}
