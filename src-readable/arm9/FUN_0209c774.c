// FUN_0209c774 - readable. matched: src/arm9/FUN_0209c774.c
/* Test whether a cooldown slot is nonzero in the selected player row [0..3] or global prefix. */
#include <psz_world_fx.h>

s32 NpcCooldownGrid_IsActive(NpcCooldownGrid *grid, s32 player_idx, s32 slot_idx)
{
    if (player_idx >= 0 && player_idx < NPC_COOLDOWN_PLAYER_COUNT)
        return WORLDFX_IS_NONZERO(grid->player_rows[player_idx][slot_idx]);
    return WORLDFX_IS_NONZERO(grid->global_slots[slot_idx]);
}
