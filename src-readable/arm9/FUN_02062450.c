// FUN_02062450 - readable. matched: src/arm9/FUN_02062450.c
/* Pack the next 0x62-byte fixed game-info beacon fragment, compute its CRC, and publish it via WM_SetGameInfo. */
#include "psz_arm_tail_v1.h"
#pragma opt_common_subs off

void MBi_SendBeaconFixed(int ggid, int tgid, u8 attr)
{
    u32 data_end = AT1_U32(g_MbBeaconWork.data) + MB_BEACON_PAYLOAD_END_OFF;

    if (g_MbBeaconWork.send_ptr + MB_BEACON_CHUNK_SIZE <= data_end)
        g_MbBeaconWork.pkt_frag_len = MB_BEACON_CHUNK_SIZE;
    else {
        u8 frag_len;
        g_MbBeaconWork.pkt_frag_len = AT1_U8(data_end - g_MbBeaconWork.send_ptr);
        frag_len = g_MbBeaconWork.pkt_frag_len;
        AT1_WM_CALL_MI_FILL16(0, g_MbBeaconWork.pkt_payload + frag_len, MB_BEACON_CHUNK_SIZE - frag_len);
    }
    {
        u32 copy_len = g_MbBeaconWork.pkt_frag_len;
        AT1_MI_COPY16_ADDR(g_MbBeaconWork.send_ptr, g_MbBeaconWork.pkt_payload, copy_len);
    }
    g_MbBeaconWork.pkt_frag_idx = g_MbBeaconWork.frag_idx;
    g_MbBeaconWork.pkt_frag_total = g_MbBeaconWork.frag_total;
    g_MbBeaconWork.pkt_seq_flags = g_MbBeaconWork.data->seq_flags;
    g_MbBeaconWork.pkt_game_flags = g_MbBeaconWork.data->game_info_flags;
    g_MbBeaconWork.pkt_file_no = g_MbBeaconWork.file_no;
    g_MbBeaconWork.pkt_ggid = g_MbBeaconWork.data->ggid;
    g_MbBeaconWork.pkt_seq_no = g_MbBeaconWork.data->seq_no;
    g_MbBeaconWork.pkt_seq_counter = g_MbBeaconWork.seq_counter++;
    g_MbBeaconWork.pkt_crc = 0;
    g_MbBeaconWork.pkt_crc = MBi_CalcBeaconCrc(&g_MbBeaconWork.pkt_crc, MB_BEACON_CRC_LEN);
    if (++g_MbBeaconWork.frag_idx < g_MbBeaconWork.frag_total)
        g_MbBeaconWork.send_ptr += MB_BEACON_CHUNK_SIZE;
    else
        g_MbBeaconWork.state = 4;
    attr |= 3;
    WMi_SetGameInfo(0, &g_MbBeaconWork.pkt_ggid, MB_BEACON_FRAME_SIZE, ggid, tgid, attr);
}
