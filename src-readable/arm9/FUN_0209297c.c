// FUN_0209297c - readable. matched: src/arm9/FUN_0209297c.c
/* Advance an active stage projectile along its velocity vector, expire after 60 ticks, and tick base. */
#include <psz_ui_v4.h>

void StageProjectile_Update(StageProjectile *proj)
{
    VecFx32 next_pos;

    if (proj->active_state == STAGE_PROJ_STATE_ACTIVE) {
        next_pos = proj->pos;
        next_pos.x += proj->velocity.x;
        next_pos.y += proj->velocity.y;
        next_pos.z += proj->velocity.z;
        StageObj_SetPos(proj, &next_pos);
        StageObj_SetTransform(proj, &next_pos, proj->yaw);
        ++proj->life_ticks;
        if (proj->life_ticks > STAGE_PROJ_MAX_TICKS)
            proj->proj_flags |= STAGE_PROJ_FLAG_EXPIRED;
        StageEffect_SetTransform(proj->effect_ctrl, &next_pos, proj->yaw);
        if (proj->life_ticks > STAGE_PROJ_TRAIL_DELAY)
            StageEffect_Tick(proj->effect_ctrl);
    }
    StageObj_TickBase(proj);
}
