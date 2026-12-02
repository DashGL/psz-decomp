// FUN_02080e04 - readable. matched: src/arm9/FUN_02080e04.c
/* Store an incoming canvas bitmap packet and notify the UI on success. */
#include <psz_status.h>

void CanvasNet_HandleBitmap(CanvasNetPacket *pkt)
{
    int player_idx = pkt->sender_id;
    u8 *pixel_buf;

    if (player_idx < 0)
        player_idx = 0;
    pixel_buf = pkt->pixels;
    if (CanvasNet_StoreBitmap(player_idx, pkt->slot_id, pixel_buf))
        CanvasUI_NotifyUpdate(pixel_buf, player_idx, pkt->slot_id);
}
