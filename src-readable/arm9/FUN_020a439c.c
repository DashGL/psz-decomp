// FUN_020a439c - readable. matched: src/arm9/FUN_020a439c.c
/* Construct a HUD text box, apply default layout metrics, compute pixel area, and clear it. */
#include <psz_hud_sys.h>

HudTextBox *HudTextBox_Init(HudTextBox *text_box, int layout_id, int width_arg, int height_arg)
{
    HudTextLayout layout;

    HudTextBox_Ctor(text_box);
    text_box->pixel_area = 0;
    layout = g_HudTextDefaultLayout;
    layout.words[0] = layout_id;
    layout.words[3] = width_arg;
    layout.words[4] = height_arg;
    text_box->pixel_area = HudTextBox_CalcExtent(text_box, HUD_TEXT_METRIC_W, width_arg);
    text_box->pixel_area *= HudTextBox_CalcExtent(text_box, HUD_TEXT_METRIC_H, height_arg);
    HudTextBox_ApplyLayout(text_box, &layout);
    HudTextBox_Clear(text_box, 0);
    return text_box;
}
