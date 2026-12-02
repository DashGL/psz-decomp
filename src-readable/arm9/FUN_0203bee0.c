// FUN_0203bee0 - readable. matched: src/arm9/FUN_0203bee0.c
/* Return base movement speed in normal mode, or 1.2x boosted speed otherwise. */
#include <psz_player.h>

extern u32 g_RunSpeedModeCtx;

s32 PlayerActor_GetEffectiveSpeed(const PlayerActor *actor)
{
    if (RunSpeedMode_IsNormal(g_RunSpeedModeCtx))
        return actor->base_move_speed;
    return rt_f64_to_i32(rt_f64_mul(PLAYER_SPEED_BOOST_SCALE,
                                    rt_i32_to_f64(actor->base_move_speed)));
}
