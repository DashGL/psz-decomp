// FUN_02038ff0 - readable. matched: src/arm9/FUN_02038ff0.c
/* Set the active bit in the PlayerActor's task-header flags word. */
#include <psz_player.h>

void PlayerActor_MarkTaskActive(PlayerActor *actor)
{
    actor->task_flags |= PLAYER_TASK_FLAG_ACTIVE;
}
