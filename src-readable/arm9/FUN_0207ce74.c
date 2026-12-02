// FUN_0207ce74 - readable. matched: src/arm9/FUN_0207ce74.c
/* Update a kind-23 projectile, syncing its hitbox and playing its one-shot launch sound. */
#include <psz_menu_sys.h>

int TechProj23_Update(TechProjExt1 *proj)
{
    int finished = TechProj_Update(&proj->proj);
    TechPoint2D center_xz;
    TechHitDesc hit_desc;
    if (!finished && TechEffectBase_IsReady(proj)) {
        if (proj->proj.hitbox_id != TECH_HITBOX_NONE) {
            center_xz.x = proj->proj.base.pos.x;
            center_xz.z = proj->proj.base.pos.z;
            TechCollider_SetCircle(&proj->proj.collider, &center_xz, proj->proj.collider.radius);
            TechCollision_UpdateHitbox(TechCollision_GetMgr(), proj->proj.hitbox_id, 0, &proj->proj.collider);
            TechHitDesc_Init(&hit_desc);
            hit_desc.owner_id = proj->proj.base.owner_id;
            hit_desc.hitbox_id = proj->proj.hitbox_id;
            hit_desc.pos_y = proj->proj.base.pos.y;
            hit_desc.power = proj->proj.base.power;
            hit_desc.actor_flags = proj->proj.base.actor_flags;
            hit_desc.hit_group = TECH_HIT_GROUP_TECH;
            hit_desc.hit_sub = TECH_HIT_SUB_PROJ23;
            TechHit_Submit(&hit_desc);
        }
        if (!proj->triggered) {
            TechSfx_PlayAtPos(TECH_SFX_GROUP_TECH, TECH_SFX_ID_PROJ23, &proj->proj.base.pos, TECH_EFFECT_NONE);
            proj->triggered = 1;
        }
    }
    return finished;
}
