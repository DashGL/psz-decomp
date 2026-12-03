// FUN_02016ea0 - readable. matched: src/arm9/FUN_02016ea0.c
/* Measure the bounding rectangle (max line width and total height) of a multi-line string. */
#include <psz_sdk_arm_v2.h>

NnsV2G2dTextRect NNS_G2dTextCanvasGetTextRect(NnsV2G2dFont *font, s32 char_space, s32 line_space, const void *text_str)
{
    NnsV2G2dTextRect bounds = {0, 0};
    s32 line_count = 1;

    while (text_str) {
        s32 line_w = NNS_G2dTextCanvasGetTextLineWidth(font, char_space, text_str, &text_str);
        if (line_w > bounds.width)
            bounds.width = line_w;
        line_count++;
    }
    bounds.height = (line_count - 1) * (line_space + font->info->line_feed) - line_space;
    return bounds;
}
