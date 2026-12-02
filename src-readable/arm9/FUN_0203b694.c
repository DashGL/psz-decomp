// FUN_0203b694 - readable. matched: src/arm9/FUN_0203b694.c
/* Return 1 when the PlayerActor is neither frozen nor Deband-locked. */
#include <psz_player.h>

#ifdef __cplusplus
extern "C" {
#endif

int PlayerActor_CanMoveFree(const PlayerActor *actor)
{
    u32 actor_flags = actor->actor_flags;
    int is_frozen = PlayerFlags_HasBitBool(actor_flags, PLAYER_FLAG_STATUS_FREEZE);

    if (!is_frozen) {
        int has_deband = PlayerFlags_HasBitBool(actor_flags, PLAYER_FLAG_STATUS_DEBAND);
        if (!has_deband)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
