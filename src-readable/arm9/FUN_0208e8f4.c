// FUN_0208e8f4 - readable. matched: src/arm9/FUN_0208e8f4.c
/* Update a StageDoor's visual state, offset position for variant-1 doors, and advance open timer. */
#include <psz_net.h>

void StageDoor_Update(StageDoor *door)
{
    s32 door_kind, visual_state, yaw_angle;
    VecFx32 door_pos, rotated_ofs, base_ofs;

    if (door->desc->variant == 1) {
        door_kind = 1;
        if (NET_FLAG_ENUM(*door->state_ptr, STAGE_FLAG_ACTIVE))
            visual_state = 0;
        else if (NET_FLAG_ENUM(*StageDoor_ResolveLinkedState(door), STAGE_FLAG_ACTIVE))
            visual_state = 2;
        else
            visual_state = 1;
    } else {
        door_kind = 0;
        if (NET_FLAG_ENUM(*door->state_ptr, STAGE_FLAG_ACTIVE))
            visual_state = 0;
        else
            visual_state = 1;
    }
    StageObjBase_GetPos(&door_pos, door);
    yaw_angle = door->init_rec->yaw;
    if (door_kind == 1) {
        base_ofs.x = 0;
        base_ofs.y = 0;
        base_ofs.z = STAGE_DOOR_OFFSET_Z;
        rotated_ofs = base_ofs;
        Math_RotateVecY(&rotated_ofs, NET_ANGLE_HALF_TURN(yaw_angle));
        door_pos.x += rotated_ofs.x;
        door_pos.y += rotated_ofs.y;
        door_pos.z += rotated_ofs.z;
    }
    StageDoorFx_UpdateVisual(door_kind, visual_state, door->desc->visual_id, &door_pos, yaw_angle);
    if (NET_FLAG_ENUM(*door->state_ptr, STAGE_FLAG_OPENING) && door->open_timer < STAGE_DOOR_OPEN_TICKS)
        door->open_timer++;
    QuestPortal_BaseClose(door);
}
