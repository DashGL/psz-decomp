// FUN_020e9b78 - readable. matched: src/arm9/FUN_020e9b78.c
/* Reset all send and receive tracking fields of a transport connection slot. */
#include "psz_upper_v6.h"

void DwcTransport_ResetConnSlot(u32 slot_index)
{
    DwcTransportCtrl **ctrl_ptr = &g_DwcTransportCtrl;
    u32 byte_offset;
    if (!*ctrl_ptr)
        return;
    byte_offset = slot_index;
    (*ctrl_ptr)->connections[byte_offset].send_cur = 0;
    (*ctrl_ptr)->connections[byte_offset].recv_cur = 0;
    (*ctrl_ptr)->connections[byte_offset].send_total = 0;
    (*ctrl_ptr)->connections[byte_offset].recv_total = 0;
    (*ctrl_ptr)->connections[byte_offset].send_state = 0;
    (*ctrl_ptr)->connections[byte_offset].recv_buf = 0;
    (*ctrl_ptr)->connections[byte_offset].recv_buf_size = 0;
    (*ctrl_ptr)->connections[byte_offset].recv_state = 0;
    (*ctrl_ptr)->connections[byte_offset].recv_header_type = 0;
}
