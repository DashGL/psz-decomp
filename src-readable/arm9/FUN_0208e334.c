// FUN_0208e334 - readable. matched: src/arm9/FUN_0208e334.c
//
// Allocates and populates door/gate/laser-fence placement nodes for the active
// stage room across its four directional exits based on exit bitmasks.

#include "psz_arm9_final_c.h"

int RoomDoorNodes_Build(FcWarpListBuilder *builder)
{
    int count, dir_idx;
    void *points;
    int node_idx, flag_idx, normal_idx, group_idx, other_idx;
    FcRoomExitTable *room;
    int slot;

    room = FC_StageAreaGetRoom(FC_StageAreaMgr, FC_STAGE_AREA_STATE->cur_room_idx);
    if (!room)
        return 0;
    count = 0;
    for (dir_idx = 0; dir_idx < 4; dir_idx++) {
        if (FC_RoomCheckExitMask(room, dir_idx, 7)) {
            if (FC_RoomCheckExitMask(room, dir_idx, 2))
                count += 2;
            else
                count++;
        }
    }
    if (count > 5)
        count = 5;
    if (count <= 0)
        return 0;
    points = 0;
    if (FC_StageGeoMgr)
        points = FC_StageGeoGetExitPairs(FC_StageGeoMgr);
    if (!points)
        return 0;
    builder->nodes = FC_AS_WARP_NODES(FC_NewArray(count * 24));
    builder->payload_buf = FC_AS_U8_PTR(FC_NewArray(count * 4));
    if (!builder->nodes || !builder->payload_buf)
        return 0;
    builder->count = FC_AS_U16(count);
    builder->cur = builder->nodes;

    node_idx = 0;
    flag_idx = 0;
    normal_idx = 0;
    group_idx = 0;
    other_idx = 0;
    for (dir_idx = 0; dir_idx < 4; dir_idx++) {
        if (dir_idx >= 0 && dir_idx < 4 && room->base_dir >= 0 && room->base_dir < 4)
            slot = (room->base_dir + dir_idx) % 4;
        else
            slot = -1;
        if (FC_RoomCheckExitMask(room, slot, 7)) {
            if (FC_RoomCheckExitMask(room, slot, 1)) {
                FC_DoorListAddNode(builder, node_idx, 0, flag_idx + 24, 0, normal_idx, group_idx, dir_idx, slot, points);
                node_idx++;
                flag_idx++;
                normal_idx++;
                group_idx++;
            } else if (FC_RoomCheckExitMask(room, slot, 2)) {
                FC_DoorListAddNode(builder, node_idx, 0, flag_idx + 24, 1, normal_idx, group_idx, dir_idx, slot, points);
                FC_DoorListAddNode(builder, node_idx + 1, 1, flag_idx + 25, 1, normal_idx, group_idx, dir_idx, slot, points);
                node_idx += 2;
                flag_idx += 2;
                normal_idx++;
                group_idx++;
            } else if (FC_RoomCheckExitMask(room, slot, 4)) {
                FC_DoorListAddNode(builder, node_idx, 2, other_idx + 41, -1, -1, group_idx, dir_idx, slot, points);
                node_idx++;
                other_idx++;
                group_idx++;
            }
        }
    }
    return 1;
}
