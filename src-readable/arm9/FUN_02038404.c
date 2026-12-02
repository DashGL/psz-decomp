// FUN_02038404 - readable. matched: src/arm9/FUN_02038404.c
// Detaches the active animation, applies the fallback always-anim, and starts loading a new motion bank.

#include <psz_player.h>

extern PlayerManager *g_PlayerManager;

int PlayerBase_StartAnimBankLoad(PlayerActor *actor, int anim_set) {
    PlayerManager *mgr = g_PlayerManager;
    if (mgr && actor->model && !PlayerManager_IsAnyAnimLoading(mgr)) {
        Model3D_DetachAnim(actor->model, 0);
        PlayerBase_PlayAlwaysAnim(actor, actor->anim_speed, 4);
        PlayerManager_LoadAnimAsync(mgr, &actor->appearance, actor->slot_index, anim_set);
        actor->anim_load_state = PLAYER_ANIM_LOAD_LOADING;
        return 1;
    }
    return 0;
}
