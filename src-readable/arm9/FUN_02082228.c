// FUN_02082228 - readable. matched: src/arm9/FUN_02082228.c
/* Shuffle placed room cells and expand a side branch from the first eligible non-start cell. */
#include <psz_gameplay_v5.h>

void RoomGen_ExpandBranch(RoomGenState *gen)
{
    u32 cell_total;
    u32 cell_idx;

    RoomCellList_Shuffle(gen->cell_list);
    cell_total = gen->cell_count;
    for (cell_idx = 0; cell_idx < cell_total; cell_idx++) {
        RoomGenCell *cell = RoomCellList_GetAt(gen->cell_list, cell_idx);

        if (cell && GP5_ENUM_ZERO(cell->flags & ROOMGEN_CELL_FLAG_START) && cell->degree < 4) {
            s32 branch_len = RoomGen_RollBranchLength(gen, gen->target_rooms - gen->placed_rooms);
            s32 grown;

            if (!branch_len)
                branch_len = 1;
            grown = RoomGen_GrowPath(gen, cell, branch_len);
            if (grown) {
                RoomGen_ConsumeQuota(gen, grown);
                cell->flags |= ROOMGEN_CELL_FLAG_BRANCHED;
                return;
            }
        }
    }
}
