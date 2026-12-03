// FUN_02060b54 - readable. matched: src/arm9/FUN_02060b54.c
/* Pack a single-byte Multiboot parent header packet and transmit it to the target child bitmap. */
#include "psz_nitro_arm_v3.h"

void MBi_SendParentHeader(u8 header_type, s32 aid_bitmap)
{
    MBCommHeader hdr;
    MBParentWork *parent_work = g_MbParentWorkD;
    hdr.type = header_type;
    MBi_PackCommHeader(&hdr, parent_work->send_buf);
    MBi_SendMPData(MB_COMM_PSTATE_CONNECTED, aid_bitmap, g_MbParentWorkD);
}
