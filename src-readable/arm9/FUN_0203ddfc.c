// FUN_0203ddfc - readable. matched: src/arm9/FUN_0203ddfc.c
// Releases spawn/movement lock flags after an area fade-in and clears camera lock via vtable slot 23.

#include <psz_player.h>

void LocalPlayer_UnlockControl(PlayerActor *actor) {
    actor->actor_flags &= ~PLAYER_FLAG_LOCK_MOVE;
    actor->actor_flags &= ~PLAYER_FLAG_SPAWN_LOCK;
    actor->vtable->clear_cam_lock(actor);
}
