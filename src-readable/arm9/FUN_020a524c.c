// FUN_020a524c - readable. matched: src/arm9/FUN_020a524c.c
/* Package a 768-byte PictoChat drawing with its two metadata bytes, push it to history, and notify listeners. */
#include <psz_ui_v5.h>

void PictoChatSys_SubmitDrawing(const void *pixel_src, s32 tag_a, s32 tag_b)
{
    PictoChatDrawingBuf packet;

    if (g_PictoChatSys.history_mgr) {
        PictoChatBuf_Init(packet.words);
        MI_CpuCopyFast(pixel_src, packet.words, PICTOCHAT_IMAGE_BYTES);
        packet.bytes[768] = tag_b;
        packet.bytes[769] = tag_a;
        PictoChatHistory_Push(g_PictoChatSys.history_mgr, packet.words);
        g_PictoChatSys.dirty_flag = 1;
        PictoChatSys_NotifyUpdated();
    }
}
