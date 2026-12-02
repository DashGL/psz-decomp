// FUN_0208ca04 - readable. matched: src/arm9/FUN_0208ca04.c
/* Apply an incoming remote item-use packet to the targeted party member when not locally controlled. */
#include <psz_net.h>

#ifdef __cplusplus
extern "C" {
#endif

void NetSync_OnRecvItemUse(NetItemUsePkt *pkt)
{
    NetActor *member = PartyMgr_GetMemberActor(pkt->slot_idx);

    if (member && NET_ACTOR_IS_NOT_LOCAL_KIND(member) && PartyMgr_GetSlotByPlayerId(pkt->slot_idx) == 1)
        PlayerAction_UseItem(member, pkt->item_words, pkt->item_arg);
}

#ifdef __cplusplus
}
#endif
