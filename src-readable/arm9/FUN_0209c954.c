// FUN_0209c954 - readable. matched: src/arm9/FUN_0209c954.c
/* Set an NPC dialogue timer explicitly or to a random [0..29] delay, then notify listener. */
#include <psz_world_fx.h>

void NpcDialogueTimer_Start(NpcDialogueTimer *timer, s32 unused_mode, s32 delay_frames)
{
    if (delay_frames > 0)
        timer->delay_frames = delay_frames;
    else {
        u64 next_rng = g_WorldRngState[1] * g_WorldRngState[0] + g_WorldRngState[2];

        g_WorldRngState[0] = next_rng;
        timer->delay_frames = ((next_rng >> 32) * NPC_DIALOGUE_RANDOM_MAX_FRAMES) >> 32;
    }
    NpcDialogue_NotifyListener(timer->owner->listener);
}
