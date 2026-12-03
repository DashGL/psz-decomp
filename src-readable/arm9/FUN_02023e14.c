// FUN_02023e14 - readable. matched: src/arm9/FUN_02023e14.c
/* Main loop of the CPS RX thread dispatching Ethernet IPv4 and ARP frames. */
#include "psz_nns_arm_v3.h"

void CPSi_RxThreadMain(void)
{
    u32 frame_len;

    while (1) {
        CpsEthFrame *frame = CPSi_PeekRxRingFrame(&frame_len);
        if (frame_len > CPS_ETH_MIN_FRAME_LEN) {
            u16 ethertype = frame->ethertype;
            switch (NNS3_SWAP16(ethertype)) {
            case CPS_ETHERTYPE_IPV4:
                CPSi_HandleIpv4Packet(frame->payload, frame_len - CPS_ETH_HDR_LEN);
                break;
            case CPS_ETHERTYPE_ARP:
                CPSi_HandleArpPacket(frame->payload, frame_len - CPS_ETH_HDR_LEN);
                break;
            }
        }
        CPSi_ConsumeRxRingPacket();
    }
}
