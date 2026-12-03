// FUN_0209ecc4 - readable. matched: src/arm9/FUN_0209ecc4.c
/* Register a validated preset into the first available slot (0..2) if the registry is not yet populated. */
#include "psz_game_v8.h"

void PresetReg_TryRegister(G8PresetRegistry *reg, void *preset)
{
    u32 slot_idx;
    if (reg->populated)
        return;
    if (!G8Preset_Validate(reg, preset))
        return;
    slot_idx = G8Preset_FindFreeSlot(reg);
    if (slot_idx < G8_PRESET_SLOT_LIMIT)
        G8Preset_Apply(&reg->slots[slot_idx], preset);
}
