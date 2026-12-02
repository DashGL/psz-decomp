// FUN_020b2ba4 - readable. matched: src/arm9/FUN_020b2ba4.c
/* Walk a chain of branch-type rooms from a source room and probabilistically propagate its tag. */
#include <psz_ui_v3.h>

void RoomGen_PropagateBranchTag(RoomGeneratorObj *gen, RoomGenRoom *source_room)
{
    if (gen->room_table) {
        s32 next_idx = RoomGridCell_GetExit(source_room, source_room->exit_dir);

        while (next_idx >= 0) {
            RoomGenRoom *room = RoomTable_Get(gen->room_table, next_idx);

            if (!room || room->room_kind != ROOM_GEN_BRANCH_TYPE)
                break;
            if (AreaGen_RandBounded(ROOM_GEN_CHANCE_DENOM) < gen->config->tag_chance)
                room->assigned_tag = source_room->branch_tag;
            next_idx = RoomGridCell_GetExit(room, room->exit_dir);
        }
    }
}
