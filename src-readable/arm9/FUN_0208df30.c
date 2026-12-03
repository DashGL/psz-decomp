// FUN_0208df30 - readable. matched: src/arm9/FUN_0208df30.c
//
// Builds stage room exit warp and trigger nodes along active doorway vectors
// from room geometry pairs, allocating single nodes in lobby mode or paired
// inner/outer nodes in field mode.

#include "psz_arm9_final_c.h"

int RoomWarpNodes_Build(FcWarpListBuilder *builder)
{
    FcAreaInfo5 params;
    int large_scale;
    FcVec2XZ delta, delta2, small_vec;
    int small_scale, mode;
    FcVec2XZ **points;
    int dir_idx;
    u8 *data;
    FcWarpNode *node2 = 0;
    u8 *data2;
    int exit_idx;
    FcRoomExitTable *room;
    u16 count, total;
    int check_idx, used;
    FcAreaMgrState *area_mgr;
    FcVec2XZ *first, *second;
    FcWarpNode *node, *other;

    area_mgr = FC_STAGE_AREA_STATE;
    params.words[0] = area_mgr->area_words[0];
    params.words[1] = area_mgr->area_words[1];
    params.words[2] = area_mgr->area_words[2];
    params.words[3] = area_mgr->area_words[3];
    params.words[4] = area_mgr->area_words[4];
    mode = FC_AreaIsLobbyMode(&params, 0);
    area_mgr = FC_STAGE_AREA_STATE;
    room = FC_StageAreaGetRoom(area_mgr, area_mgr->cur_room_idx);
    if (!room)
        return 0;
    count = 0;
    for (check_idx = 0; check_idx < 4; check_idx++)
        if (FC_RoomHasExitType(room, check_idx))
            count = FC_AS_U16(count + 1);
    if (mode)
        total = count;
    else
        total = FC_AS_U16(count * 2);
    if (!count)
        return 0;
    points = 0;
    if (FC_StageGeoMgr)
        points = FC_StageGeoGetExitPairs(FC_StageGeoMgr);
    if (!points)
        return 0;
    builder->nodes = FC_AS_WARP_NODES(FC_NewArray(24 * total));
    builder->payload_buf = FC_AS_U8_PTR(FC_NewArray(4 * total));
    if (!builder->nodes || !builder->payload_buf)
        return 0;
    builder->count = total;
    builder->cur = builder->nodes;
    used = 0;
    large_scale = 40960;
    dir_idx = 0;
    do {
        if (dir_idx >= 0 && dir_idx < 4 && room->base_dir >= 0 && room->base_dir < 4)
            exit_idx = (room->base_dir + dir_idx) % 4;
        else
            exit_idx = -1;
        if (!FC_RoomHasExitType(room, exit_idx))
            continue;
        if (mode) {
            node = &builder->nodes[used];
            data = builder->payload_buf + 4 * used;
            first = points[dir_idx];
            second = FC_EXIT_OUTER(points, dir_idx);
            if (first && second) {
                int dz = second->z - first->z;
                int dx = second->x - first->x;
                delta.x = dx;
                delta.z = dz;
                FC_Vec2NormalizeXZ(&delta);
                FC_Vec2ScaleXZ(&delta, &large_scale);
                node->x = second->x + delta.x;
                node->y = 0;
                node->z = second->z + delta.z;
            } else {
                node->x = 0;
                node->y = 0;
                node->z = 0;
            }
            node->angle = 0;
            node->a = -1;
            node->b = 0;
            node->c = 2;
            node->d = 4;
            node->e = used + 20;
            node->data = data;
            data[0] = exit_idx;
            FC_MemSet(data + 1, 0, 3);
        } else {
            node2 = &builder->nodes[used];
            other = &builder->nodes[used + count];
            data2 = builder->payload_buf + 4 * used;
            first = points[dir_idx];
            second = FC_EXIT_OUTER(points, dir_idx);
            if (first && second) {
                int dz = second->z - first->z;
                int dx = second->x - first->x;
                delta2.x = dx;
                delta2.z = dz;
                FC_Vec2NormalizeXZ(&delta2);
                small_vec.x = delta2.x;
                small_vec.z = delta2.z;
                small_scale = 8192;
                FC_Vec2ScaleXZ(&small_vec, &small_scale);
                FC_Vec2ScaleXZ(&delta2, &large_scale);
                node2->x = second->x + delta2.x;
                node2->y = 0;
                node2->z = second->z + delta2.z;
                other->x = second->x + small_vec.x;
                other->y = 0;
                other->z = second->z + small_vec.z;
            } else {
                node2->x = 0;
                node2->y = 0;
                node2->z = 0;
                other->x = 0;
                other->y = 0;
                other->z = 0;
            }
            node2->angle = 0;
            node2->a = -1;
            node2->b = 0;
            node2->c = 2;
            node2->d = 4;
            node2->e = used + 20;
            node2->data = data2;
            data2[0] = exit_idx;
            FC_MemSet(data2 + 1, 0, 3);
            other->angle = 0;
            other->a = 0;
            other->b = 1;
            other->c = 30;
            other->d = 4;
            other->e = used + 45;
            other->data = data2;
        }
        used++;
    } while (++dir_idx < 4u);
    return 1;
}
