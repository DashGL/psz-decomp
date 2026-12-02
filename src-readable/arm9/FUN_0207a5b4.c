// FUN_0207a5b4 - readable. matched: src/arm9/FUN_0207a5b4.c
/* Release a technique projectile's active collision hitbox if one is assigned. */
#include <psz_menu_sys.h>

void TechProj_ReleaseHitbox(TechProj *proj)
{
    u32 hitbox_id = proj->hitbox_id;
    if (hitbox_id != TECH_HITBOX_NONE_U32) {
        TechCollision_ReleaseHitbox(TechCollision_GetMgr(), hitbox_id);
        proj->hitbox_id = TECH_HITBOX_NONE;
    }
}
