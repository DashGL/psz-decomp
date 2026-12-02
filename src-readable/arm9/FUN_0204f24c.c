// FUN_0204f24c - readable. matched: src/arm9/FUN_0204f24c.c
/* Compute the base-10 audio slot offset for a party member or stage object entity ID. */
#include <psz_stage_v3.h>

u32 BattleEntity_GetAudioSlotOffset(s32 entity_id, s32 local_id)
{
    u32 slot_offset = BATTLE_AUDIO_SLOT_STRIDE;
    if (EntityId_IsPartyV3(entity_id)) {
        if (local_id == entity_id)
            entity_id = 0;
        else if (entity_id == 0)
            entity_id = local_id;
        slot_offset += BATTLE_AUDIO_SLOT_STRIDE * entity_id;
    } else if (EntityId_IsObjectV3(entity_id))
        slot_offset += BATTLE_AUDIO_SLOT_STRIDE * BATTLE_OBJECT_SLOT_INDEX(entity_id);
    return slot_offset;
}
