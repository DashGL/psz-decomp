// FUN_020bb34c - readable. matched: src/arm9/FUN_020bb34c.c
/* Transmit a child wireless payload when within the selected parent's child MTU and ready. */
#include <psz_engine_ext.h>

s32 Wireless_SendChildData(void *payload, u32 byte_len)
{
    if (byte_len > g_WirelessParentSel.parent_desc->max_child_send_size)
        return 0;
    if (g_WirelessMgrExt_DAT.send_ready) {
        g_WirelessMgrExt_DAT.send_ready = 0;
        return Wireless_PortSendRaw(payload, byte_len);
    }
    return 0;
}
