// FUN_0203aee0 - readable. matched: src/arm9/FUN_0203aee0.c
/* Map the player's current action state and alt-stance flag bit into a 0..7 stance code. */
#include <psz_stage_ext.h>

s32 PlayerActor_GetStanceCode(PlayerActorExt *actor)
{
    switch (actor->action_state) {
    case 5:
    case 6:
    case 9:
        {
            u32 alt_stance = (actor->flags & PLAYER_FLAG_ALT_STANCE) != 0;
            if (alt_stance)
                return 4;
            return 1;
        }
    case 10:
        {
            u32 alt_stance = (actor->flags & PLAYER_FLAG_ALT_STANCE) != 0;
            if (alt_stance)
                return 5;
            return 2;
        }
    case 11:
        {
            u32 alt_stance = (actor->flags & PLAYER_FLAG_ALT_STANCE) != 0;
            if (alt_stance)
                return 6;
            return 3;
        }
    case 12:
        return 7;
    default:
        return 0;
    }
}
