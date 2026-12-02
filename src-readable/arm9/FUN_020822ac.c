// FUN_020822ac - readable. matched: src/arm9/FUN_020822ac.c
/* Select the exit/boss room from deep dead-end cells (optionally shuffled) or the deepest leaf. */
#include <psz_gameplay_v5.h>

void RoomGen_SelectBossRoom(RoomGenState *gen, s32 shuffle_exit)
{
    u32 cand_list[21];
    u32 best_depth, cell_total, cell_idx;
    RoomGenCell *chosen;

    RoomCellList_Init(cand_list);
    best_depth = 0;
    chosen = 0;
    cell_total = gen->cell_count;
    for (cell_idx = 0; cell_idx < cell_total; cell_idx++) {
        RoomGenCell *cell = RoomCellList_GetAt(gen->cell_list, cell_idx);

        if (cell && GP5_SELECT_ZERO(cell->flags & ROOMGEN_CELL_FLAG_START) && cell->degree == 1) {
            if (GP5_AS_U32(cell->depth) >= 4)
                RoomCellList_Push(cand_list, cell);
            if (GP5_AS_U32(cell->depth) > best_depth) {
                best_depth = cell->depth;
                chosen = cell;
            }
        }
    }
    if (cand_list[20]) {
        if (shuffle_exit) {
            RoomCellList_Shuffle(cand_list);
            chosen = RoomCellList_PopBack(cand_list);
        } else
            chosen = RoomCellList_GetFirst(cand_list);
    }
    if (chosen) {
        chosen->flags |= ROOMGEN_CELL_FLAG_EXIT;
        gen->exit_x = chosen->grid_x;
        gen->exit_y = chosen->grid_y;
    }
}
