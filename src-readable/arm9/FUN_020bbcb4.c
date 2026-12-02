// FUN_020bbcb4 - readable. matched: src/arm9/FUN_020bbcb4.c
/* Release all heap-allocated WM command, scan, parent, and receive buffers. */
#include <psz_engine_ext.h>

void Wireless_FreeBuffers(void)
{
    psz_delete_array(g_WirelessMgrExt_DAT.cmd_buf);
    psz_delete_array(g_WirelessMgrExt_DAT.work_buf);
    if (g_WirelessMgrExt_DAT.has_parent_bufs) {
        psz_delete_array(g_WirelessMgrExt_DAT.parent_buf_a);
        psz_delete_array(g_WirelessMgrExt_DAT.parent_buf_b);
    }
    psz_delete_array(g_WirelessMgrExt_DAT.recv_buf);
    psz_delete_array(g_WirelessMgrExt_DAT.scan_buf);
    psz_delete_array(g_WirelessMgrExt_DAT.parent_desc);
    psz_delete_array(g_WirelessMgrExt_DAT.bss_desc_buf);
    g_WirelessMgrExt_DAT.bss_desc_buf = 0;
}
