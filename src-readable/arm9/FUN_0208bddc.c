// FUN_0208bddc - readable. matched: src/arm9/FUN_0208bddc.c
/* Render a smoothed 6-segment HUD bar gauge using normal, low-warning, or disabled segment sprites. */
#include "psz_game_v9.h"

void HudGauge_DrawBar(G9HudGaugeWidget *gauge)
{
    G9ClassIconTable normal_icons, low_icons;
    G9GaugeDrawCmd draw_cmd;
    void *local_actor;
    s32 cur_val, bar_px, full_segs, partial_px, prev_px, pos_x, seg_idx, tex_ctx, low_full, normal_full;
    if (gauge->max_val > G9_GAUGE_MAX_VAL)
        gauge->max_val = G9_GAUGE_MAX_VAL;
    if (gauge->cur_val > gauge->max_val)
        gauge->cur_val = gauge->max_val;
    cur_val = gauge->cur_val;
    bar_px = (((10000 * cur_val) / gauge->max_val) * G9_GAUGE_BAR_PIXELS) / 10000;
    prev_px = gauge->display_px;
    if (prev_px >= 0) {
        if (bar_px < prev_px - 2) {
            bar_px = prev_px - 2;
            if (bar_px < 0)
                bar_px = 0;
        }
        if (bar_px > prev_px + 3) {
            bar_px = prev_px + 3;
            if (bar_px > G9_GAUGE_BAR_PIXELS)
                bar_px = G9_GAUGE_BAR_PIXELS;
        }
    }
    full_segs = bar_px / G9_GAUGE_SEG_PIXELS;
    partial_px = bar_px % G9_GAUGE_SEG_PIXELS;
    if (!full_segs && !partial_px && cur_val > 0)
        partial_px = 1;
    local_actor = g_G9LocalPlayer;
    if (local_actor) {
        if (G9Actor_HasActiveBuff(local_actor) == 1)
            gauge->color_state = 1;
        else
            gauge->color_state = 2;
    }
    if (gauge->color_state != 1) {
        if (bar_px < G9_GAUGE_LOW_THRESHOLD)
            gauge->color_state = 0;
        else
            gauge->color_state = 2;
    }
    if (local_actor && !G9Player_HasGaugeEnabled(local_actor)) {
        pos_x = G9_GAUGE_START_X;
        for (seg_idx = 0; seg_idx < G9_GAUGE_SEG_COUNT; seg_idx++) {
            G9UiIcon_DrawAt(G9_GAUGE_DISABLED_ICON, pos_x, G9_GAUGE_POS_Y, G9UiTexMgr_GetGaugeCtx(G9UiTexMgr_GetInstance()));
            pos_x += G9_GAUGE_STEP_X;
        }
        return;
    }
    normal_icons = g_G9GaugeNormalIcons;
    low_icons = g_G9GaugeLowIcons;
    tex_ctx = G9UiTexMgr_GetGaugeCtx(G9UiTexMgr_GetInstance());
    vec16_zero(G9_AS_VECFX16_PTR(&draw_cmd));
    draw_cmd.pos_x = G9_GAUGE_START_X;
    draw_cmd.pos_y = G9_GAUGE_POS_Y;
    low_full = low_icons.sprite_ids[7];
    normal_full = normal_icons.sprite_ids[7];
    for (seg_idx = 0; seg_idx < full_segs; seg_idx++) {
        draw_cmd.sprite_id = G9_AS_U16(gauge->color_state == 0 ? low_full : normal_full);
        G9UiSprite_Draw(&draw_cmd, G9_AS_VOID_PTR(tex_ctx));
        draw_cmd.pos_x += G9_GAUGE_STEP_X;
    }
    if (partial_px) {
        draw_cmd.sprite_id = gauge->color_state == 0 ? low_icons.sprite_ids[partial_px - 1] : normal_icons.sprite_ids[partial_px - 1];
        G9UiSprite_Draw(&draw_cmd, G9_AS_VOID_PTR(tex_ctx));
    }
    gauge->display_px = bar_px;
}
