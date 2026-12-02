// FUN_0209c754 - readable. matched: src/arm9/FUN_0209c754.c
/* Clear a cooldown slot to 0 in the selected player row [0..3] or global prefix. */
#include <psz_world_fx.h>

void NpcCooldownGrid_ClearSlot(NpcCooldownGrid *grid, s32 player_idx, s32 slot_idx)
{
    if (player_idx >= 0 && player_idx < NPC_COOLDOWN_PLAYER_COUNT)
        grid->player_rows[player_idx][slot_idx] = 0;
    else
        grid->global_slots[slot_idx] = 0;
}
