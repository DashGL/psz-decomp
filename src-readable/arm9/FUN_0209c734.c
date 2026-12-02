// FUN_0209c734 - readable. matched: src/arm9/FUN_0209c734.c
/* Store a biased cooldown timer (timer_val + 2) in the player row or global prefix. */
#include <psz_world_fx.h>

void NpcCooldownGrid_SetTimer(NpcCooldownGrid *grid, s32 player_idx, s32 slot_idx, u32 timer_val)
{
    if (player_idx >= 0 && player_idx < NPC_COOLDOWN_PLAYER_COUNT)
        grid->player_rows[player_idx][slot_idx] = timer_val + NPC_COOLDOWN_TIMER_BIAS;
    else
        grid->global_slots[slot_idx] = timer_val + NPC_COOLDOWN_TIMER_BIAS;
}
