// FUN_0207c790 - readable. matched: src/arm9/FUN_0207c790.c
/* Construct a kind-22 technique projectile with no locked target. */
#include <psz_menu_sys.h>

TechProj22 *TechProj22_Ctor(TechProj22 *proj)
{
    TechProj_Ctor(&proj->proj);
    proj->proj.base.vtable = g_TechProj22Vtable;
    proj->state_a = 0;
    proj->target_id = TECH_TARGET_NONE_U32;
    proj->state_c = 0;
    return proj;
}
