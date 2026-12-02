// FUN_0207975c - readable. matched: src/arm9/FUN_0207975c.c
/* Linearly blend two quest camera presets across sixteen interpolation steps (0..16). */
#include <psz_gameplay_v5.h>

void QuestCam_BlendPreset(void *unused_ctx, QuestCamPreset *dst, QuestCamPreset *from_p, QuestCamPreset *to_p, s32 step)
{
    s32 inv_step;

    if (step < 0 || step > QUEST_CAM_BLEND_STEPS)
        return;
    inv_step = QUEST_CAM_BLEND_STEPS - step;
    dst->pitch = GP5_AS_U16((to_p->pitch * step + from_p->pitch * inv_step) >> 4);
    dst->yaw = GP5_AS_U16((to_p->yaw * step + from_p->yaw * inv_step) >> 4);
    dst->roll = GP5_AS_U16((to_p->roll * step + from_p->roll * inv_step) >> 4);
    dst->distance = (to_p->distance * step + from_p->distance * inv_step) >> 4;
    dst->height_offset = (to_p->height_offset * step + from_p->height_offset * inv_step) >> 4;
}
