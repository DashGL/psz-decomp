// FUN_0203e3a8 - readable. matched: src/arm9/FUN_0203e3a8.c
// Clears the local camera-lock flag when player input is not currently locked.

#include <psz_player.h>

void LocalPlayer_ClearCameraLock(PlayerActor *actor) {
    if (!PlayerActor_IsControlLocked(actor))
        actor->local_flags &= ~PLAYER_LOCAL_FLAG_CAM_LOCK;
}
