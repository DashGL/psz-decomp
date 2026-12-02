// FUN_0203ad60 - readable. matched: src/arm9/FUN_0203ad60.c
/* Apply ground-zone lighting/fog index to the player model, weapon parts, and Mag parts. */
#include <psz_player.h>

void PlayerActor_SetGroundZone(PlayerActor *actor, u32 zone_id)
{
    PlayerModel3D *body_mdl = actor->model;
    PlayerEquipPart *part;
    PlayerModel3D *part_mdl;

    if (body_mdl && body_mdl->nns_render_obj)
        RenderObj_SetGroundZone(body_mdl->nns_render_obj, zone_id);
    if (actor->weapon_render) {
        part = actor->weapon_render->left_part;
        if (part) {
            part_mdl = part->model;
            if (part_mdl && part_mdl->nns_render_obj)
                RenderObj_SetEquipGroundZone(part_mdl->nns_render_obj, 0, zone_id);
        }
        part = actor->weapon_render->right_part;
        if (part) {
            part_mdl = part->model;
            if (part_mdl && part_mdl->nns_render_obj)
                RenderObj_SetEquipGroundZone(part_mdl->nns_render_obj, 0, zone_id);
        }
    }
    if (actor->mag_render) {
        part = actor->mag_render->left_part;
        if (part) {
            part_mdl = part->model;
            if (part_mdl && part_mdl->nns_render_obj)
                RenderObj_SetEquipGroundZone(part_mdl->nns_render_obj, 0, zone_id);
        }
        part = actor->mag_render->right_part;
        if (part) {
            part_mdl = part->model;
            if (part_mdl && part_mdl->nns_render_obj)
                RenderObj_SetEquipGroundZone(part_mdl->nns_render_obj, 0, zone_id);
        }
    }
}
