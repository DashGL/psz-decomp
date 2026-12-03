// FUN_020da80c - readable. matched: src/arm9/FUN_020da80c.c
/* Allocate and zero DWC Auto-Connect work buffers, configure AP options, and start the NitroWiFi WCM subsystem. */
#include "psz_arm9_final_d.h"

int FdDwcAc_Startup(FdDwcAcConfig *cfg)
{
    int wcm_status;

    FD_DWC_AC_MEM_CTRL = cfg->alloc_fn(1, sizeof(FdDwcAcMemCtrl));
    FdMi_CpuClearFast(0, FD_DWC_AC_MEM_CTRL, sizeof(FdDwcAcMemCtrl));
    FD_DWC_AC_MEM_CTRL_PTR->alloc_fn = cfg->alloc_fn;
    FD_DWC_AC_MEM_CTRL_PTR->free_fn = cfg->free_fn;
    FD_DWC_AC_MEM_CTRL_PTR->flag9 = 1;
    FD_DWC_AC_MEM_CTRL_PTR->flag16 = 1;
    FD_DWC_AC_MEM_CTRL_PTR->active = 1;
    FD_DWC_AC_WORK = FdDwcAc_Alloc(0x10, sizeof(FdDwcAcWork));
    FD_DWC_AC_WCM_BUF = FdDwcAc_Alloc(2, 0x2300);
    FD_DWC_AC_NET_CFG = FdDwcAc_Alloc(4, 0x58);
    FD_DWC_AC_ALLOC_WRAP = FdDwcAc_Alloc(8, sizeof(FdDwcAcAllocWrap));
    FdMi_CpuClearFast(0, FD_DWC_AC_WORK, sizeof(FdDwcAcWork));
    FdMi_CpuClearFast(0, FD_DWC_AC_WCM_BUF, 0x2300);
    FdMi_CpuClearFast(0, FD_DWC_AC_NET_CFG, 0x58);
    FdMi_CpuClearFast(0, FD_DWC_AC_ALLOC_WRAP, sizeof(FdDwcAcAllocWrap));
    FD_DWC_AC_WORK_PTR->option_cfg = cfg->option;
    FD_DWC_AC_WORK_PTR->connect_type = cfg->connect_type;
    FD_DWC_AC_ALLOC_WRAP_PTR->alloc_fn = cfg->alloc_fn;
    FD_DWC_AC_ALLOC_WRAP_PTR->free_fn = cfg->free_fn;
    FD_DWC_AC_ALLOC_WRAP_PTR->reserved = 0;
    FD_DWC_AC_WORK_PTR->ap_type = cfg->ap_type;
    FD_DWC_AC_WORK_PTR->retry_mode = cfg->retry_mode;
    FdDwcCfg_InitWork(FD_AS_U32(FD_DWC_AC_WORK));
    wcm_status = FdWcm_Startup(FD_DWC_AC_WCM_BUF, 0x2300);
    if (wcm_status == 1 || wcm_status > 4) {
        FdDwcAc_Cleanup();
        return 0;
    }
    return 1;
}
