// FUN_020bb098 - readable. matched: src/arm9/FUN_020bb098.c
/* Copy 4 signed member ID bytes from a wireless packet payload into a member list. */
#include <psz_engine.h>

void Wireless_CopyMemberIds(WirelessMemberList *dst, WirelessMemberPacket *pkt)
{
    s32 slot;

    for (slot = 0; slot < WIRELESS_MEMBER_ID_COUNT; slot++)
        dst->member_ids[slot] = pkt->member_ids[slot];
}
