// FUN_020b179c - readable. matched: src/arm9/FUN_020b179c.c
/* Advance a spiraling FX projectile's position, emit periodic trail particles via RNG, and trigger 2D SE. */
#include <psz_ui_v7.h>

void SpiralFx_Update(SpiralFxObj *fx)
{
    s32 trig_idx = (fx->move_yaw >> 4) * 2;
    VecFx32 zero_vel;
    VecFx32 world_pos;
    s16 screen_xy[2];

    fx->position.x += (g_SinCosFxTable[trig_idx] * fx->move_speed) >> 12;
    fx->position.z += (g_SinCosFxTable[trig_idx + 1] * fx->move_speed) >> 12;
    if (fx->frame_counter > fx->max_frames) {
        zero_vel.x = 0;
        zero_vel.y = 0;
        zero_vel.z = 0;
        SpiralFx_SetVelocity(fx, &zero_vel);
        fx->fx_state = SPIRAL_FX_END_STATE;
        SpiralFx_StopAnim(fx->anim_obj);
        SpiralFx_EmitParticle(fx, 122, fx->trail_anchor, FX32_ONE);
    } else
        fx->move_yaw += SPIRAL_FX_YAW_STEP;
    if (fx->frame_counter % 4 == 0) {
        u64 next_rng = g_GlobalLcgRng.mul * g_GlobalLcgRng.state + g_GlobalLcgRng.inc;
        g_GlobalLcgRng.state = next_rng;
        if (UIV7_LCG_MOD3_ZERO(next_rng))
            SpiralFx_EmitParticle(fx, 140, fx->trail_anchor, FX32_ONE);
    }
    if (fx->frame_counter % 25 == 0) {
        UiV7_Vec3Copy(&world_pos, &fx->position);
        Minimap_ProjectCameraPos(screen_xy, Audio3D_GetContext(), &world_pos, 0);
        Sound_PlaySe(SPIRAL_FX_SE_BANK, 1, screen_xy[0], screen_xy[1], fx->se_channel);
    }
    ++fx->frame_counter;
}
