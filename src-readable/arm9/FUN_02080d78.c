// FUN_02080d78 - readable. matched: src/arm9/FUN_02080d78.c
/* Allocate, populate, and send a 780-byte canvas bitmap packet when online. */
#include <psz_status.h>

int CanvasNet_SendBitmap(void *unused_ctx, int slot_id, const void *pixels, int mode)
{
    CanvasNetPacket *pkt;

    if (NetSession_IsOffline())
        return 0;
    pkt = psz_new(CANVAS_NET_PKT_BYTES);
    if (pkt) {
        pkt->opcode = CANVAS_NET_OPCODE_INIT;
        pkt->sender_id = 0;
        pkt->packet_type = 0;
        pkt->sub_type = 0;
        pkt->seq = 0;
        pkt->slot_id = 0;
        pkt->_pad07 = 0;
        crt_clear(pkt->pixels, CANVAS_PIXELS_BYTES);
        pkt->mode = 0;
        pkt->_pad309 = 0;
        crt_clear(pkt->tail, sizeof(pkt->tail));
        pkt->packet_type = CANVAS_NET_TYPE_BITMAP;
        pkt->sub_type = 0;
        pkt->opcode = CANVAS_NET_OPCODE_SEND;
    }
    if (pkt) {
        pkt->slot_id = slot_id;
        pkt->mode = mode;
        MI_CpuCopyFast(pixels, pkt->pixels, CANVAS_PIXELS_BYTES);
        NetSession_SendPacket(pkt);
        psz_delete(pkt);
        return 1;
    }
    return 0;
}
