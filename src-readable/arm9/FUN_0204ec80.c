// FUN_0204ec80 - readable. matched: src/arm9/FUN_0204ec80.c
/* Build a single-unit item grant packet and deliver it to the indexed party member actor. */
#include <psz_stage_ext.h>

s32 PartyActor_GrantItemByVal(s32 member_id, u32 item_val)
{
    ItemGrantPacket send_pkt;
    ItemGrantPacket build_pkt;
    s32 granted = 0;
    void *member_actor = StageExt_PartyGetMemberActor(member_id);
    if (member_actor) {
        StageExt_ItemDescBuildGrant(&build_pkt, item_val, 1);
        send_pkt = build_pkt;
        granted = StageExt_PartyActorGrantItem(member_actor, &send_pkt, 1);
    }
    return granted;
}
