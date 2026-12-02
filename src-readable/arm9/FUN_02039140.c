// FUN_02039140 - readable. matched: src/arm9/FUN_02039140.c
// Plays an indexed bank animation using the per-state blend table, or flags pending idle reset while loading.

#include <psz_player.h>

extern const PlayerAnimBlendTable g_PlayerAnimBlendTable;

int PlayerActor_TryPlayBankAnim(PlayerActor *actor, int anim_idx, int speed, int blend_mode) {
    if (!PlayerActor_IsInAnimLoadState(actor)) {
        PlayerAnimBlendTable blend_tbl;
        u32 blend_frames = 0;
        u32 cur_state;
        blend_tbl = g_PlayerAnimBlendTable;
        cur_state = actor->state;
        if (blend_mode == 4 && cur_state < PLAYER_STATE_BLEND_COUNT)
            blend_frames = blend_tbl.frames[cur_state];
        return PlayerBase_PlayBankAnim(actor, anim_idx, speed, blend_frames);
    }
    actor->actor_flags |= PLAYER_FLAG_PENDING_IDLE;
    return 0;
}
