// FUN_0204ede0 - readable. matched: src/arm9/FUN_0204ede0.c
/* Touch the party member actor and look up the general item parameter record for a 4-byte item key. */
#include <psz_stage_ext.h>

void PartyActor_LookupGeneralItem(s32 member_id, const ItemKey4 *src_key)
{
    ItemKey4 item_key;
    StageExt_PartyGetMemberActor(member_id);
    item_key = *src_key;
    StageExt_ItemGetGeneralParam(&item_key);
}
