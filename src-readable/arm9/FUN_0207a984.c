// FUN_0207a984 - readable. matched: src/arm9/FUN_0207a984.c
/* Construct a kind-17 technique projectile and clear its velocity and state words. */
#include <psz_menu_sys.h>

TechProj17 *TechProj17_Ctor(TechProj17 *proj)
{
    VecFx32 zero_vel;
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj17Vtable;
    proj->angle_acc = 0;
    zero_vel.x = 0;
    zero_vel.y = 0;
    zero_vel.z = 0;
    proj->vel = zero_vel;
    proj->state_a = 0;
    proj->state_b = 0;
    proj->state_c = 0;
    proj->state_d = 0;
    proj->state_e = 0;
    proj->state_f = 0;
    return proj;
}
