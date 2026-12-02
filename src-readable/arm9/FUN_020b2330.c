// FUN_020b2330 - readable. matched: src/arm9/FUN_020b2330.c
/* Clear the sub-map text box and draw a vertically centered multi-line string if provided. */
#include <psz_ui_v3.h>

void SubMapText_DrawCentered(SubMapTextPanel *panel, const s8 *text)
{
    s32 line_count;
    s32 draw_y;

    HudTextBox_Clear(panel->text_box, 0);
    if (text) {
        line_count = TextLayout_CountLines(text);
        draw_y = (SUB_MAP_TEXT_BOX_HEIGHT - line_count * SUB_MAP_TEXT_LINE_HEIGHT) >> 1;
        if (line_count >= SUB_MAP_TEXT_LONG_LINES)
            draw_y -= SUB_MAP_TEXT_LONG_SHIFT;
        TextLayer_DrawControlStr(panel->text_box, text, SUB_MAP_TEXT_CENTER_X, draw_y, HUD_TEXT_ALIGN_CENTER);
    }
}
