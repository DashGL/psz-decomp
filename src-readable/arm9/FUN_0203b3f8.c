// FUN_0203b3f8 - readable. matched: src/arm9/FUN_0203b3f8.c
/* Return 1 when the PlayerActor is in a hitstun/knockdown/damage state (20..22, 27, 28). */
#include <psz_player.h>

int PlayerActor_IsInDamageState(const PlayerActor *actor)
{
    int cur_state = actor->state;

    if (cur_state == 20 || cur_state == 21 || cur_state == 27 ||
        cur_state == 28 || cur_state == 22)
        return 1;
    return 0;
}
