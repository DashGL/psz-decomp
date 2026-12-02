// FUN_02092a10 - readable. matched: src/arm9/FUN_02092a10.c
/* Launch an inactive stage projectile with a new state value and initial velocity vector. */
#include <psz_ui_v4.h>

void StageProjectile_Launch(StageProjectile *proj, const VecFx32 *vel_vec, u32 state_val)
{
    if (proj->active_state != STAGE_PROJ_STATE_ACTIVE) {
        StageObj_SetState(proj, state_val);
        proj->velocity = *vel_vec;
    }
}
