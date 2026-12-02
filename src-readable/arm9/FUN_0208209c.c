// FUN_0208209c - readable. matched: src/arm9/FUN_0208209c.c
/* Expand a room generator cell in a cardinal direction, link neighbors, and expand grid bounds. */
#include <psz_game_v6.h>

s32 RoomGen_ExpandCell(G6RoomGenerator *gen, G6RoomCell *origin_cell, s32 dir)
{
    s32 step_x;
    s32 step_y;

    if (origin_cell->grid_x < 0 || origin_cell->grid_y < 0)
        return 0;
    step_x = 0;
    step_y = 0;
    if (!RoomDir_GetOffset(&step_x, &step_y, dir))
        return 0;
    {
        s32 next_x = origin_cell->grid_x + step_x;
        s32 next_y = origin_cell->grid_y + step_y;
        G6RoomCell *next_cell = RoomGrid_GetCell(gen->grid_data, next_x, next_y);
        s32 rev_dir;
        s32 bound_val;

        if (G6_SELECT_NZ(next_cell->flags & 1u))
            return 0;
        if (G6_SELECT_NZ(next_cell->flags & 2u))
            return 0;
        rev_dir = RoomDir_Opposite(dir);
        next_cell->flags |= 2u;
        next_cell->exit_count = 1;
        next_cell->entry_dir = rev_dir;
        next_cell->depth = G6_AS_S8(origin_cell->depth + 1);
        next_cell->room_id = G6_AS_S8(gen->next_room_id);
        RoomCell_SetLink(next_cell, rev_dir, origin_cell->room_id);
        ++gen->next_room_id;
        ++origin_cell->exit_count;
        RoomCell_SetLink(origin_cell, dir, next_cell->room_id);
        next_cell->grid_x = G6_AS_S8(next_x);
        next_cell->grid_y = G6_AS_S8(next_y);
        RoomList_PushCell(gen->open_list, next_cell);
        RoomList_PushCell(gen->all_list, next_cell);
        bound_val = gen->min_x;
        if (bound_val > next_x)
            bound_val = next_x;
        gen->min_x = bound_val;
        bound_val = gen->max_x;
        if (bound_val < next_x)
            bound_val = next_x;
        gen->max_x = bound_val;
        bound_val = gen->min_y;
        if (bound_val > next_y)
            bound_val = next_y;
        gen->min_y = bound_val;
        bound_val = gen->max_y;
        if (bound_val < next_y)
            bound_val = next_y;
        gen->max_y = bound_val;
    }
    return 1;
}
