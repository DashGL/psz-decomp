// FUN_020bb324 - readable. matched: src/arm9/FUN_020bb324.c
/* Transmit a parent wireless payload when within the parent MTU and send slot is ready. */
#include <psz_engine_ext.h>

s32 Wireless_SendParentData(void *payload, u32 byte_len)
{
    if (byte_len > g_WirelessMgrExt_DAT.parent_desc->max_parent_send_size)
        return 0;
    if (g_WirelessMgrExt_DAT.send_ready) {
        g_WirelessMgrExt_DAT.send_ready = 0;
        return Wireless_PortSendRaw(payload, byte_len);
    }
    return 0;
}
