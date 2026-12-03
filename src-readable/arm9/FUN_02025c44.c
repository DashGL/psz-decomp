// FUN_02025c44 - readable. matched: src/arm9/FUN_02025c44.c
/* Populate the CPS startup structure from SOCL config, register callbacks, and launch CPS. */
#pragma opt_propagation off
#include "psz_nns_arm_v4.h"

void SOCLi_InitCpsStack(void)
{
    SoclCpsInitConfig4 *cps_cfg = &g_SoclCpsInitCfg;
    SoclConfig4 *socl_cfg = g_SoclConfig4;
    u32 tmp_val;
    s32 mtu_val, rwin_val;

    MI_CpuFill8(cps_cfg, 0, SOCL_CPS_CONFIG_BYTES);
    g_SoclSystemState4.alloc_fn = NNS4_U32(socl_cfg->alloc_fn);
    g_SoclSystemState4.free_fn = NNS4_U32(socl_cfg->free_fn);
    g_SoclSystemState4.link_up_fn = NNS4_U32(SOCLi_LinkIsUpCallback4);
    g_SoclSystemState4._unk24 = 0;
    g_SoclSystemState4._unk28 = 0;
    g_SoclSystemState4.cps_host_id = g_SoclSystemState4.host_id_init;

    tmp_val = socl_cfg->lan_buf_size;
    if (!tmp_val)
        tmp_val = SOCL_CPS_DEFAULT_LAN_BUF;
    cps_cfg->lan_buf_size = tmp_val;

    tmp_val = socl_cfg->lan_buf_ptr;
    if (!tmp_val)
        tmp_val = NNS4_U32(g_SoclConfig4->alloc_fn(cps_cfg->lan_buf_size));
    cps_cfg->lan_buf = tmp_val;

    mtu_val = socl_cfg->mtu;
    rwin_val = socl_cfg->rwin;
    if (!mtu_val)
        mtu_val = SOCL_CPS_DEFAULT_MTU;
    if (!rwin_val)
        rwin_val = SOCL_CPS_DEFAULT_RWIN;
    g_SoclTcpSockParam[1] = NNS4_U16(rwin_val);
    g_SoclTcpSockParam[2] = NNS4_U16(rwin_val / 2);
    cps_cfg->mss = mtu_val - SOCL_CPS_MTU_HDR_OVERHEAD;
    g_CpsMyIp4 = 0;

    {
        u32 use_dhcp = socl_cfg->use_dhcp;
        u32 one_val = 1;

        if (use_dhcp) {
            cps_cfg->mode = 0;
            cps_cfg->dhcp_cb = NNS4_U32(SOCLi_StaticIpCallback4);
            g_SoclSystemState4.use_static_ip = one_val;
            cps_cfg->host_ip_ref = g_SoclSystemState4.host_ip_cached;
        } else {
            g_SoclSystemState4.use_static_ip = 0;
            cps_cfg->mode = one_val;
            cps_cfg->dhcp_cb = NNS4_U32(SOCLi_DhcpCallback4);
        }
    }

    tmp_val = socl_cfg->cps_thread_prio;
    if (!tmp_val)
        tmp_val = SOCL_CPS_DEFAULT_PRIO;
    CPS_SetThreadPriority4(tmp_val);
    WCMi_SetDcfRecvCallback4(NNS4_FN_PTR(CPSi_QueueRxPacket4));
    CPSi_SetHostConfigFlag4(NNS4_FN_PTR(SOCL_ClearTrashList4));
    CPS_Startup4(cps_cfg);
}
