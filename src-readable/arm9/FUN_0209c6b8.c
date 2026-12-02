// FUN_0209c6b8 - readable. matched: src/arm9/FUN_0209c6b8.c
/* Tick down active NPC dialogue cooldown timers across global and per-player rows. */
#include <psz_world_fx.h>

void NpcCooldownGrid_Tick(NpcCooldownGrid *grid)
{
    s32 glob_idx = 0;

    for (; glob_idx < NPC_COOLDOWN_GLOBAL_COUNT; glob_idx++) {
        if (grid->global_slots[glob_idx] >= NPC_COOLDOWN_TIMER_BIAS) {
            grid->global_slots[glob_idx]--;
            if (grid->global_slots[glob_idx] <= NPC_COOLDOWN_TIMER_BIAS)
                grid->global_slots[glob_idx] = 0;
        }
    }
    {
        s32 row_idx;
        s32 col_idx;

        for (row_idx = 0; row_idx < NPC_COOLDOWN_PLAYER_COUNT; row_idx++) {
            for (col_idx = 0; col_idx < NPC_COOLDOWN_PLAYER_ACTIVE_COLS; col_idx++) {
                if (grid->player_rows[row_idx][col_idx] >= NPC_COOLDOWN_TIMER_BIAS) {
                    grid->player_rows[row_idx][col_idx]--;
                    if (grid->player_rows[row_idx][col_idx] <= NPC_COOLDOWN_TIMER_BIAS)
                        grid->player_rows[row_idx][col_idx] = 0;
                }
            }
        }
    }
}
