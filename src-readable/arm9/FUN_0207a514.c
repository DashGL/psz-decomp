// FUN_0207a514 - readable. matched: src/arm9/FUN_0207a514.c
/* Initialize a base technique projectile from a spawn request, level, and launch parameters. */
#include <psz_menu_sys.h>

void TechProj_Init(TechProj *proj, TechEffectRequest *request, s32 tech_level, s32 init_a, s32 init_b)
{
    TechPoint2D center_xz;
    TechEffectBase_InitFromReq(proj, request, 0);
    proj->init_param_a = init_a;
    proj->init_param_b = init_b;
    proj->move_speed = request->move_speed;
    proj->tech_level = tech_level;
    proj->tech_tier = TechMath_DivInt(proj->tech_level - 1, TECH_TIER_STRIDE);
    proj->spawned_sub = 0;
    proj->initial_rot_x = proj->base.rot_x;
    proj->initial_rot_y = proj->base.rot_y;
    center_xz.x = proj->base.pos.x;
    center_xz.z = proj->base.pos.z;
    TechCollider_SetCircle(&proj->collider, &center_xz, TECH_PROJ_COLLIDER_RADIUS);
    TechMotion_Init(proj->motion_state);
    TechHitProxy_BindCollider(proj->hit_proxy, &proj->collider);
    proj->scale_factor = TECH_PROJ_SCALE_ONE;
    proj->hitbox_id = TECH_HITBOX_NONE;
}
