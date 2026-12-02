// FUN_020826ec - readable. matched: src/arm9/FUN_020826ec.c
/* Classify a generated room cell into its tile shape kind (0..6) and rotation (0..3) from its 4 links. */
#include <psz_game_v6.h>

s32 RoomGen_ClassifyCellShape(void *unused_gen, s32 *out_kind, s32 *out_rot, G6RoomCell *cell)
{
    s8 *cell_links;
    s32 dir_idx;

    *out_kind = -1;
    *out_rot = -1;
    cell_links = cell->links;
    if (cell->exit_count == 4) {
        *out_kind = 3;
        *out_rot = RoomGen_RandRange(4);
    } else if (cell->exit_count == 3) {
        *out_kind = 2;
        for (dir_idx = 0; dir_idx < G6_ROOM_LINK_DIRS; ++dir_idx) {
            if (cell_links[dir_idx] < 0) {
                *out_rot = dir_idx;
                break;
            }
        }
    } else if (cell->exit_count == 2) {
        if ((cell_links[0] >= 0 && cell_links[2] >= 0) ||
            (cell_links[0] < 0 && cell_links[2] < 0)) {
            *out_kind = 0;
            if (cell_links[0] >= 0)
                *out_rot = 2 * RoomGen_RandRange(2);
            else
                *out_rot = 2 * RoomGen_RandRange(2) + 1;
        } else {
            *out_kind = 1;
            for (dir_idx = 0; dir_idx < G6_ROOM_LINK_DIRS; ++dir_idx) {
                if (cell_links[dir_idx] >= 0 && cell_links[(dir_idx + 1) % 4] >= 0) {
                    *out_rot = dir_idx;
                    break;
                }
            }
        }
    } else if (cell->exit_count == 1) {
        if (G6_SELECT_NZ(cell->flags & 4u))
            *out_kind = 5;
        else if (G6_SELECT_NZ(cell->flags & 8u))
            *out_kind = 6;
        else
            *out_kind = 4;
        for (dir_idx = 0; dir_idx < G6_ROOM_LINK_DIRS; ++dir_idx) {
            if (cell_links[dir_idx] >= 0) {
                *out_rot = (dir_idx + 2) % 4;
                break;
            }
        }
    }
    return *out_rot != -1 && *out_kind != -1;
}
