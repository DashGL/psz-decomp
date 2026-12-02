// FUN_0208346c - readable. matched: src/arm9/FUN_0208346c.c
/* Pop and return the top entry from a 4-slot room stack when its count is in [1, 4], else 0. */
#include <psz_gameplay_v2.h>

s32 RoomStack4_Pop(RoomStack4 *stack)
{
    s32 top_count = stack->count;
    if (top_count > 0 && top_count <= ROOM_STACK4_MAX) {
        top_count--;
        stack->count = top_count;
        return stack->entries[top_count];
    }
    return 0;
}
