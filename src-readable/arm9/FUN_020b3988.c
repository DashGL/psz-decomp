// FUN_020b3988 - readable. matched: src/arm9/FUN_020b3988.c
/* Advance an ambient swarm agent's noisy orbital angle, radius, and height with vertical bounds bounce. */
#include <psz_ui_v7.h>

void SwarmAgent_UpdateOrbit(SwarmAgentObj *agent, s32 reset_orbit)
{
    s32 jitter_fx = LcgRng_NextMod(&g_GlobalLcgRng, 4095) - 2048;
    s32 yaw_u16;

    agent->orbit_angle += agent->orbit_speed;
    if (UIV7_TO_U32(agent->orbit_angle) >= 65536 || reset_orbit) {
        if (reset_orbit)
            agent->orbit_radius = SWARM_RADIUS_BASE + UiV7_FxMulRound(LcgRng_NextMod(&g_GlobalLcgRng, 4095), SWARM_RADIUS_SPAN);
        else
            agent->orbit_angle = 0;
        agent->orbit_radius += UiV7_FxMulRound(jitter_fx, SWARM_NOISE_SCALE);
        if (agent->orbit_radius <= SWARM_RADIUS_MIN)
            agent->orbit_radius = SWARM_RADIUS_MIN;
    }
    agent->velocity.y = UiV7_FxMulRound(jitter_fx, SWARM_NOISE_SCALE);
    agent->position.x += agent->velocity.x;
    agent->position.y += agent->velocity.y;
    agent->position.z += agent->velocity.z;
    if (agent->position.y < SWARM_HEIGHT_MIN)
        SwarmAgent_BounceHeight(&agent->position, &agent->velocity);
    else if (agent->position.y >= SWARM_HEIGHT_MAX)
        SwarmAgent_BounceHeight(&agent->position, &agent->velocity);
    if (!(agent->orbit_speed & 1)) {
        yaw_u16 = UIV7_TO_U16(agent->orbit_angle);
        agent->position.x = UiV7_FxMulRound(g_SinCosFxTable[(yaw_u16 >> 4) * 2 + 1], agent->orbit_radius);
        yaw_u16 = UIV7_TO_U16(agent->orbit_angle);
        agent->position.z = UiV7_FxMulRound(g_SinCosFxTable[(yaw_u16 >> 4) * 2], agent->orbit_radius);
    } else {
        yaw_u16 = 65535 - UIV7_TO_U16(agent->orbit_angle);
        agent->position.x = UiV7_FxMulRound(g_SinCosFxTable[(yaw_u16 >> 4) * 2 + 1], agent->orbit_radius);
        yaw_u16 = 65535 - UIV7_TO_U16(agent->orbit_angle);
        agent->position.z = UiV7_FxMulRound(g_SinCosFxTable[(yaw_u16 >> 4) * 2], agent->orbit_radius);
    }
}
