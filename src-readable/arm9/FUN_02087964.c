// FUN_02087964 - readable. matched: src/arm9/FUN_02087964.c
//
// Registers and initializes a player visual-chat speech bubble: decodes the
// 128x48 pixel buffer, computes horizontal centering and screen stacking,
// selects mode-specific sound/animation timing, and uploads its texture.

#include "psz_arm9_final_c.h"

void ChatBubble_Setup(FcChatBubble *bubble, void *desc, void *image, int mode)
{
    int bounds[4], count, slot_idx, abs_x, abs_y, inside;
    u8 *pixels;

    FC_EffectBaseInit(bubble, desc, 0);
    FC_ChatBubbleSlots[bubble->owner_slot] = bubble;
    bubble->state = 0;
    bubble->display_mode = mode;
    bubble->tex_buf = FC_AS_U8_PTR(FC_AllocAligned(2048, 32));
    if (bubble->tex_buf) {
        FC_CPU_FILL_FAST_ZERO(bubble->tex_buf, 2048);
        pixels = bubble->tex_buf + 128;
        FC_ChatDecodeImage(image, pixels);
        bounds[0] = 0;
        bounds[1] = 128;
        bounds[2] = 0;
        bounds[3] = 48;
        FC_ChatMeasureBounds(pixels, bounds);
        DC_FlushRange(bubble->tex_buf, 2048);
        bubble->tex_ready = 1;
        bubble->bound_left = bounds[0];
        bubble->bound_right = bounds[1];
    }
    bubble->bound_width = bubble->bound_right - bubble->bound_left;
    bubble->center_offset = -((128 - bubble->bound_width) << 12) / 128;
    count = 0;
    for (slot_idx = 0; slot_idx < 4; slot_idx++)
        if (slot_idx != bubble->owner_slot && FC_ChatBubbleSlots[slot_idx] &&
            !FC_ChatBubbleSlots[slot_idx]->stacked_flag)
            ++count;
    bubble->stacked_flag = FC_ENUM_BOOL_INV(count < 2);
    if (!FC_ChatIsSuppressed() && FC_PlayerSlotActive(bubble->owner_slot))
        bubble->visible_flag = 1;
    FC_ChatComputeScreenPos(bubble);
    FC_ChatRefreshStack();
    inside = 0;
    if (bubble->has_screen_pos) {
        abs_x = bubble->screen_x;
        if (abs_x <= 0)
            abs_x = -abs_x;
        if (abs_x < 2986) {
            abs_y = bubble->screen_y;
            if (abs_y <= 0)
                abs_y = -abs_y;
            if (abs_y < 2239)
                inside = 1;
        }
    }
    if (inside) {
        bubble->draw_x = bubble->screen_x - bubble->center_offset;
        bubble->draw_y = bubble->screen_y;
    } else {
        bubble->draw_x = bubble->default_x;
        bubble->draw_y = bubble->default_y;
    }
    bubble->draw_z = -5461;
    switch (bubble->display_mode) {
    default:
    case 0:
        bubble->fade_frames = 4;
        FC_SfxPlay2D(1, 13, 0, 0, -1);
        break;
    case 1:
        bubble->fade_frames = 2;
        bubble->anim_speed = 218;
        bubble->anim_scale = 8192;
        FC_SfxPlay2D(1, 14, 0, 0, -1);
        break;
    case 2:
        bubble->fade_frames = 8;
        bubble->anim_speed = 82;
        bubble->anim_scale = 4096;
        FC_SfxPlay2D(1, 15, 0, 0, -1);
        break;
    }
    bubble->fade_counter = bubble->fade_frames;
    bubble->step_alpha = 1365 / bubble->fade_frames;
    if (bubble->tex_buf) {
        bubble->active_handle = FC_ChatAcquireSlot(bubble->owner_slot);
        if (bubble->active_handle) {
            bubble->total_ticks = ((bubble->fade_frames << 1) + 90) * bubble->tick_scale;
            FC_ChatUploadTexture(bubble);
        } else {
            bubble->fallback_state = 2;
            bubble->expired = 1;
        }
    }
    bubble->layer_id = 12;
}
