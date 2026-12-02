// FUN_020391f8 - readable. matched: src/arm9/FUN_020391f8.c
// Forwards a fallback always-anim playback request to PlayerBase_PlayAlwaysAnim.

#include <psz_player.h>

void PlayerActor_PlayAlwaysAnim(PlayerActor *actor, int speed, int blend_frames) {
    PlayerBase_PlayAlwaysAnim(actor, speed, blend_frames);
}
