// FUN_02053508 - readable. matched: src/arm9/FUN_02053508.c
/* Register a WM port receive callback and immediately invoke it with a PORT_INIT event under IRQ lock. */
#include "psz_arm_tail_v1.h"

int WM_SetPortCallback(int port, At1WmPortCbFn callback, int arg)
{
    At1WmPortInitEvent init_evt;
    int irq_state;
    int err;

    if (callback) {
        AT1_MI_CpuFill8(&init_evt, 0, sizeof(init_evt));
        init_evt.api_id = WM_APIID_PORT_RECV;
        init_evt.err_code = WM_ERRCODE_SUCCESS;
        init_evt.state = WM_STATECODE_PORT_INIT;
        init_evt.port = AT1_U16(port);
        init_evt.recv_buf = 0;
        init_evt.data = 0;
        init_evt.length = 0;
        init_evt.aid = 0xffff;
        init_evt.arg = arg;
        init_evt.seq_no = 0;
        OS_GetMacAddress(init_evt.mac_addr);
    }
    irq_state = AT1_OS_DisableInterrupts();
    err = WMi_CheckInitialized();
    if (err) {
        AT1_OS_RestoreInterrupts(irq_state);
        return err;
    }
    {
        At1WmArm9PortEntry *port_entry = WMi_GetPortEntry(WMi_GetSystemWork(), port);
        port_entry->callback = AT1_FN_PTR(callback);
        port_entry->ds_info = AT1_PTR(arg);
    }
    if (callback) {
        init_evt.connected_aid_bitmap = WMi_GetConnectedAidBitmap();
        init_evt.my_aid = WMi_IsParentMode();
        callback(&init_evt);
    }
    AT1_OS_RestoreInterrupts(irq_state);
    return WM_ERRCODE_SUCCESS;
}
