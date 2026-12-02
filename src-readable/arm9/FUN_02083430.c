// FUN_02083430 - readable. matched: src/arm9/FUN_02083430.c
/* Populate a 4-direction stack with directions 0..3 and shuffle them using the quest RNG. */
#include <psz_gameplay_v3.h>

RoomDirStack *RoomDirStack_InitShuffled(RoomDirStack *stack)
{
    u32 idx;
    stack->count = 0;
    stack->dirs[0] = 0;
    stack->dirs[3] = 3;
    stack->dirs[2] = 2;
    stack->dirs[1] = 1;
    stack->count = ROOM_DIR_COUNT_U32;
    for (idx = 0; idx < ROOM_DIR_COUNT_U32; idx++) {
        u32 swap_idx = Gp3_QuestRngNextMod(Gp3_QuestRngGetInstance(), ROOM_DIR_COUNT_U32);
        u32 saved_dir = stack->dirs[swap_idx];
        stack->dirs[swap_idx] = stack->dirs[idx];
        stack->dirs[idx] = saved_dir;
    }
    return stack;
}
