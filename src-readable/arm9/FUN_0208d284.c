// FUN_0208d284 - readable. matched: src/arm9/FUN_0208d284.c
/* Update a remote party member's current HP, max HP, Photon Blast gauge, and HUD mirrors. */
#include <psz_net.h>

void NetSync_OnRecvHpUpdate(NetHpUpdatePkt *pkt)
{
    s32 slot_idx = pkt->slot_idx;

    if (PartyMgr_GetSlotHudState(slot_idx) == NET_HUD_STATE_REMOTE) {
        u16 max_hp = pkt->max_hp;
        u16 cur_hp = pkt->cur_hp;
        s16 pb_val;
        NetActor *slot_actor;

        if (cur_hp > max_hp)
            cur_hp = max_hp;
        pb_val = pkt->pb_gauge;
        slot_actor = PartyMgr_GetSlotActor(slot_idx);
        if (slot_actor) {
            NetPlayerHpSub *hp_sub;

            PlayerActor_SetMaxHp(slot_actor, max_hp);
            hp_sub = &slot_actor->hp_sub;
            hp_sub->cur_hp = cur_hp;
            hp_sub->pb_gauge = pb_val;
        }
        {
            NetPlayerHudRec *hud_rec = PartyMgr_GetSlotHudRec(slot_idx);

            if (hud_rec)
                hud_rec->max_hp = max_hp;
        }
        {
            u16 *hp_mirror = PartyMgr_GetSlotHpPtr(slot_idx);

            if (hp_mirror)
                *hp_mirror = cur_hp;
        }
    }
}
