// FUN_0207a44c - readable. matched: src/arm9/FUN_0207a44c.c
/* Construct a base technique projectile, initializing default parameters and its 2D collider. */
#include <psz_menu_sys.h>

TechProj *TechProj_Ctor(TechProj *proj)
{
    TechPoint2D center_xz;
    TechEffectBase_Ctor(proj);
    proj->base.vtable = g_TechProjVtableInit;
    proj->init_param_a = TECH_PROJ_DEFAULT_COUNT;
    proj->init_param_b = TECH_EFFECT_NONE;
    proj->spawned_sub = 0;
    proj->move_speed = 0;
    proj->tech_level = 0;
    proj->tech_tier = 0;
    proj->initial_rot_x = 0;
    proj->initial_rot_y = 0;
    proj->hitbox_id = TECH_HITBOX_NONE;
    center_xz.x = proj->base.pos.x;
    center_xz.z = proj->base.pos.z;
    TechCollider_SetCircle(&proj->collider, &center_xz, TECH_PROJ_COLLIDER_RADIUS);
    TechMotion_Init(proj->motion_state);
    TechHitProxy_BindCollider(proj->hit_proxy, &proj->collider);
    proj->scale_factor = TECH_PROJ_SCALE_ONE;
    return proj;
}
