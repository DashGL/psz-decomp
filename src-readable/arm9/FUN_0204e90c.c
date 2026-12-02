// FUN_0204e90c - readable. matched: src/arm9/FUN_0204e90c.c
/* Copy a party member's world position into the output vector when valid. */
#include <psz_stage_v3.h>

s32 BattleParty_GetMemberPos(VecFx32 *out_pos, s32 member_id)
{
    s32 found = 0;
    VecFx32 member_pos;
    if (EntityId_IsPartyV3(member_id)) {
        BattlePartyActorV3 *actor = PartyMgr_GetMemberActorV3(member_id);
        if (actor) {
            vec3_copy(&member_pos, &actor->world_pos);
            *out_pos = member_pos;
            found = 1;
        }
    }
    return found;
}
