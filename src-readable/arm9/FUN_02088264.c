// FUN_02088264 - readable. matched: src/arm9/FUN_02088264.c
/* Project a speech bubble's world anchor to screen space and compute its clamped tail triangle vertices. */
#include <psz_ui_v6.h>

s32 SpeechBubble_ComputeTailVerts(SpeechBubbleCtrl *ctrl, VecFx32 *left_vert, VecFx32 *right_vert, VecFx32 *tip_vert)
{
    VecFx32 projected;
    VecFx32 anchor;
    s32 dy_anchor;

    if (!ctrl->tail_enabled)
        return 0;
    anchor.x = ctrl->world_anchor.x;
    anchor.y = ctrl->world_anchor.y;
    anchor.z = ctrl->world_anchor.z;
    MTX_MultVec43(&anchor, g_SpeechCameraMtx, &projected);
    tip_vert->x = ctrl->screen_x - projected.x - ctrl->tail_offset_x;
    tip_vert->y = ctrl->screen_y - projected.y;
    tip_vert->z = SPEECH_BUBBLE_TAIL_Z;
    dy_anchor = tip_vert->y - projected.y;
    {
        s32 abs_dy = dy_anchor >= 0 ? dy_anchor : -dy_anchor;
        s32 step_y;
        s32 step_x;
        s32 len_sq;

        if (abs_dy < SPEECH_BUBBLE_MIN_DY)
            return 0;
        left_vert->x = -SPEECH_BUBBLE_BASE_HALF_W;
        left_vert->y = dy_anchor > 0 ? SPEECH_BUBBLE_BASE_Y : -SPEECH_BUBBLE_BASE_Y;
        left_vert->z = tip_vert->z;
        right_vert->x = SPEECH_BUBBLE_BASE_HALF_W;
        right_vert->y = left_vert->y;
        right_vert->z = tip_vert->z;
        step_y = (tip_vert->y - left_vert->y) / 3;
        step_x = (tip_vert->x - left_vert->x) / 3;
        len_sq = UIV6_FX32_MUL_ROUND(step_x, step_x) + UIV6_FX32_MUL_ROUND(step_y, step_y);
        if (len_sq > SPEECH_BUBBLE_CLAMP_LEN_SQ) {
            s32 clamp_scale = FX_Div(SPEECH_BUBBLE_CLAMP_NUM, FX_Sqrt(len_sq));
            tip_vert->x = left_vert->x + UIV6_FX32_MUL_ROUND(step_x, clamp_scale);
            tip_vert->y = left_vert->y + UIV6_FX32_MUL_ROUND(step_y, clamp_scale);
        }
    }
    return 1;
}
