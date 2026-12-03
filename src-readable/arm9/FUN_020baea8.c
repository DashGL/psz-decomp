// FUN_020baea8 - readable. matched: src/arm9/FUN_020baea8.c
/* Pump outgoing packets from the wireless link send ring for parent (512B) or child (192B) mode. */
#include "psz_upper_v7.h"

void WirelessLink_PumpSendQueue(UpperWirelessLink *link)
{
    s32 chunk_len;
    if (!Wireless_IsLinkReady(link))
        return;
    switch (link->role_mode) {
    case 1:
        if (Wireless_GetLinkState() != UPPER_WIRELESS_STATE_PARENT)
            return;
        if (link->tx_pending) {
            if (Wireless_SendParentPacket(link->tx_buf, link->tx_len))
                link->tx_pending = 0;
            return;
        }
        chunk_len = RingBuf_PeekChunk(link->send_ring, link->tx_buf, UPPER_WIRELESS_PARENT_MAX);
        if (chunk_len > 0) {
            link->tx_len = chunk_len;
            link->tx_pending = 0;
            if (!Wireless_SendParentPacket(link->tx_buf, link->tx_len))
                RingBuf_RollbackLastRead(link->send_ring);
        }
        break;
    case 2:
        if (Wireless_GetLinkState() != UPPER_WIRELESS_STATE_CHILD)
            return;
        if (link->tx_pending) {
            if (Wireless_SendChildPacket(link->tx_buf, link->tx_len))
                link->tx_pending = 0;
            return;
        }
        chunk_len = RingBuf_PeekChunk(link->send_ring, link->tx_buf, UPPER_WIRELESS_CHILD_MAX);
        if (chunk_len > 0) {
            u16 child_len = chunk_len;
            link->tx_len = child_len;
            link->tx_pending = 0;
            if (!Wireless_SendChildPacket(link->tx_buf, child_len))
                RingBuf_RollbackLastRead(link->send_ring);
        }
        break;
    }
}
