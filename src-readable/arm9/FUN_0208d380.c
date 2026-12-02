// FUN_0208d380 - readable. matched: src/arm9/FUN_0208d380.c
/* Forward an incoming remote player animation ID and flag byte to the resolved party slot actor. */
#include <psz_net.h>

void NetSync_OnRecvPlayerAnim(NetPlayerAnimPkt *pkt)
{
    NetActor *slot_actor = PartyMgr_GetSlotActor(pkt->slot_idx);

    if (slot_actor)
        PlayerActor_SetNetAnim(slot_actor, pkt->anim_id, pkt->anim_flags);
}
