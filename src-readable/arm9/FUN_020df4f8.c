// FUN_020df4f8 - readable. matched: src/arm9/FUN_020df4f8.c
/* Allocate the DWC NetCheck work and HTTP contexts, initialize its thread queue, and start the check thread. */
#include "psz_upper_v9.h"

s32 DwcNetCheck_Create(const DwcNetCheckParam *cfg)
{
    DwcMemAllocFn allocator = cfg->alloc_fn;
    void *mem;
    if (g_DwcNetCheckGlobal.work)
        return DWC_NETCHECK_ERR_START;
    mem = allocator(g_DwcNetCheckAllocTag, DWC_NETCHECK_WORK_SIZE);
    g_DwcNetCheckGlobal.work = mem;
    if (!mem)
        return DWC_NETCHECK_ERR_START;
    MI_CpuFill8(mem, 0, DWC_NETCHECK_WORK_SIZE);
    g_DwcNetCheckGlobal.work->result_code = DWC_NETCHECK_INIT_RESULT;
    g_DwcNetCheckGlobal.work->cfg = *cfg;
    if (g_DwcNetCheckGlobal.http)
        return DWC_NETCHECK_ERR_START;
    mem = allocator(g_DwcNetCheckHttpAllocTag, DWC_HTTP_WORK_SIZE);
    g_DwcNetCheckGlobal.http = mem;
    if (!mem)
        return DWC_NETCHECK_ERR_START;
    g_DwcNetCheckGlobal.state = 0;
    Upper9_OsInitThreadQueue(g_DwcNetCheckGlobal.work->thread_queue);
    DwcNetCheck_StartThread();
    return 0;
}
