// FUN_020625e4 - readable. matched: src/arm9/FUN_020625e4.c
/* Assemble and broadcast a multiboot volatile user-info beacon frame with up to 4 changed child records. */
#define AT1_MB_USE_VOLATILE_BEACON
#include "psz_arm_tail_v1.h"

void MBi_SendBeaconVolatile(int ggid, int tgid, u8 attr)
{
    int idx, rec_count;
    u16 changed_bmp;

    if (g_MbVolatileBeaconWork.file_no != g_MbVolatileBeaconWork.src->active_file_no)
        MBi_ResetVolatileBeacon();
    g_MbVolatileBeaconWork.pkt.type = 2;
    g_MbVolatileBeaconWork.pkt.game_flags = g_MbVolatileBeaconWork.src->game_info_flags;
    g_MbVolatileBeaconWork.pkt.file_no = g_MbVolatileBeaconWork.file_no;
    g_MbVolatileBeaconWork.pkt.ggid = g_MbVolatileBeaconWork.src->ggid;
    g_MbVolatileBeaconWork.pkt.seq_no = g_MbVolatileBeaconWork.src->seq_no;
    g_MbVolatileBeaconWork.pkt.seq_counter = g_MbVolatileBeaconWork.seq_counter++;
    g_MbVolatileBeaconWork.pkt.parent_state = g_MbVolatileBeaconWork.src->parent_state;
    g_MbVolatileBeaconWork.pkt.user_bitmap = g_MbVolatileBeaconWork.src->user_bitmap;
    g_MbVolatileBeaconWork.pkt.boot_bitmap = g_MbVolatileBeaconWork.src->boot_bitmap;
    if (!g_MbVolatileBeaconWork.cb_mode && g_MbVolatileBeaconWork.cb)
        g_MbVolatileBeaconWork.cb(g_MbVolatileBeaconWork.src->ggid);
    for (idx = 0; idx < 8; idx++)
        g_MbBeaconTailBytes[idx] = g_MbVolatileBeaconWork.src->tail_info[idx];
    AT1_WM_CALL_MI_FILL16(0, g_MbVolatileBeaconWork.pkt.records, sizeof(g_MbVolatileBeaconWork.pkt.records));
    changed_bmp = AT1_U16(g_MbVolatileBeaconWork.src->sent_bitmap ^ g_MbVolatileBeaconWork.src->user_bitmap);
    rec_count = 0;
    for (idx = 0; idx < 15; idx++) {
        if (changed_bmp & (2u << idx)) {
            AT1_WM_CALL_MI_COPY16(&g_MbVolatileBeaconWork.src->recs[idx],
                                  &g_MbVolatileBeaconWork.pkt.records[rec_count], sizeof(At1MbUserRecord));
            rec_count++;
            g_MbVolatileBeaconWork.src->sent_bitmap |= (2 << idx);
            if (rec_count == 4)
                break;
        }
    }
    if (AT1_U32(rec_count) < 4)
        g_MbVolatileBeaconWork.pkt.records[rec_count].hi = 0;
    g_MbVolatileBeaconWork.pkt.crc = 0;
    g_MbVolatileBeaconWork.pkt.crc = MBi_CalcBeaconCrc(&g_MbVolatileBeaconWork.pkt.crc, MB_BEACON_CRC_LEN);
    if (g_MbVolatileBeaconWork.src->sent_bitmap == g_MbVolatileBeaconWork.src->user_bitmap)
        g_MbVolatileBeaconWork.state = 1;
    WMi_SetGameInfo(0, &g_MbVolatileBeaconWork.pkt, sizeof(At1MbVolatilePacket), ggid, tgid, AT1_U8(attr | 3));
    if (g_MbVolatileBeaconWork.cb_mode == 1 && g_MbVolatileBeaconWork.cb)
        g_MbVolatileBeaconWork.cb(g_MbVolatileBeaconWork.src->ggid);
}
