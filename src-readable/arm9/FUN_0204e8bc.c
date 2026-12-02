// FUN_0204e8bc - readable. matched: src/arm9/FUN_0204e8bc.c
/* Resolve the world position of a party member, stage object, or field actor by entity ID. */
#include <psz_stage_v3.h>

s32 BattleEntity_GetTargetPos(VecFx32 *out_pos, s32 entity_id, s32 slot_idx)
{
    s32 found = 0;
    if (EntityId_IsPartyV3(entity_id))
        found = BattleParty_GetMemberPos(out_pos, entity_id);
    else if (EntityId_IsObjectV3(entity_id))
        found = BattleObject_GetSlotPos(out_pos, entity_id, slot_idx);
    else if (EntityId_IsFieldActorV3(entity_id))
        found = FieldActor_GetPosByIdV3(out_pos, entity_id);
    return found;
}
