// FUN_02081f98 - readable. matched: src/arm9/FUN_02081f98.c
/* Choose starting grid coordinates from the start mode and register the root room cell. */
#include <psz_gameplay_v5.h>

void RoomGen_InitStartRoom(RoomGenState *gen, s32 start_mode)
{
    RoomGenCell *start_cell;

    if (start_mode >= ROOMGEN_MAX_BRANCHES)
        start_mode = 0;
    if (start_mode < 0) {
        gen->start_x = RoomGen_RandRange(7);
        gen->start_y = RoomGen_RandRange(ROOMGEN_MAX_BRANCHES) + 1;
    } else {
        gen->start_x = 3;
        gen->start_y = ROOMGEN_MAX_BRANCHES - start_mode;
    }
    gen->max_x = gen->start_x;
    gen->min_x = gen->max_x;
    gen->max_y = gen->start_y;
    gen->min_y = gen->max_y;
    start_cell = RoomGen_GetGridCell(gen->grid_storage, gen->start_x, gen->start_y);
    start_cell->flags |= ROOMGEN_CELL_FLAG_ROOT_INIT;
    start_cell->depth = 0;
    start_cell->room_index = GP5_AS_U8(gen->placed_rooms);
    ++gen->placed_rooms;
    start_cell->grid_x = GP5_AS_S8(gen->start_x);
    start_cell->grid_y = GP5_AS_S8(gen->start_y);
    RoomCellList_Push(gen->cell_list, start_cell);
    RoomGen_AttachCell(gen, start_cell, 0);
}
