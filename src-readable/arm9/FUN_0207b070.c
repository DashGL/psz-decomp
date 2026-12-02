// FUN_0207b070 - readable. matched: src/arm9/FUN_0207b070.c
/* Update a kind-18 technique projectile, syncing its hitbox, checking walls, and spawning periodic trail effects. */
#include <psz_menu_sys.h>

int TechProj18_Update(TechProjExt2 *proj)
{
    TechPoint2D center_xz;
    TechHitDesc hit_desc;
    TechEffectRequest trail_req;
    int finished = TechProj_Update(&proj->proj);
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
            hit_desc.hit_sub = TECH_HIT_SUB_PROJ18;
            TechHit_Submit(&hit_desc);
            if ((proj->proj.base.actor_flags & TECH_ACTOR_FLAG_COLLIDE) && !TechStage_CheckWallBounds(&proj->proj.base.pos, TECH_PROJ_WALL_CHECK_DIST))
                return 1;
        }
        ++proj->sub_counter;
        if (proj->sub_counter > proj->sub_limit) {
            TechRequest_Reset(&trail_req);
            trail_req.pos = proj->proj.base.pos;
            trail_req.effect_kind = TECH_EFFECT_KIND_TRAIL32;
            trail_req.owner_id = proj->proj.base.owner_id;
            TechEffect_Dispatch(&trail_req, proj->proj.tech_tier, 0);
            proj->sub_counter = 0;
        }
    }
    return finished;
}
