// FUN_0206181c - readable. matched: src/arm9/FUN_0206181c.c
/* Register a MultiBoot downloadable program into a free parent slot and start the cache task thread if needed. */
#define FB_SELF_0206181C
#include "psz_arm9_final_b.h"

int MB_RegisterFile(u8 *resource, u8 *settings)
{
    u8 slot = 0xff;
    u32 saved_irq;
    u8 slot_idx;
    u8 *record;

    saved_irq = FbOs_DisableInterrupts();
    if (!FbMb_IsParentActive()) {
        FbOs_RestoreInterrupts(saved_irq);
        return 0;
    }
    if (g_FbMbWorkPtr->count + 1 > 16) {
        FbOs_RestoreInterrupts(saved_irq);
        return 0;
    }
    for (slot_idx = 0; slot_idx < 16; slot_idx++) {
        if (g_FbMbWorkPtr->slots[slot_idx].resource == resource) {
            FbOs_RestoreInterrupts(saved_irq);
            return 0;
        }
        if (!g_FbMbWorkPtr->slots[slot_idx].active) {
            slot = slot_idx;
            break;
        }
    }
    if (slot_idx == 16) {
        FbOs_RestoreInterrupts(saved_irq);
        return 0;
    }

    g_FbMbWorkPtr->slots[slot].resource = resource;
    record = g_FbMbWorkPtr->slots[slot].record;
    FbMb_BuildDownloadHeader(record, settings);
    FbMi_CpuCopy8(resource + FB_MB_RES_KEY_OFF, record + FB_MB_REC_KEY_OFF, 0x20);
    if (!FbMb_BuildSegTable(g_FbMbWorkPtr->slots[slot].seg_table, record)) {
        FbOs_RestoreInterrupts(saved_irq);
        return 0;
    }

    FbMb_InitBeaconBuf(g_FbMbWorkPtr->slots[slot].beacon_buf, resource, g_FbMbWorkPtr->parent_info);
    g_FbMbWorkPtr->slots[slot].slot_id = slot;
    FbMb_FinalizeBeacon(g_FbMbWorkPtr->slots[slot].beacon_buf);
    {
        u8 serial = g_FbMbFileSerial;
        u8 next_serial = serial + 1;

        g_FbMbWorkPtr->slots[slot].serial = serial;
        g_FbMbWorkPtr->slots[slot].init_mask = 1;
        g_FbMbWorkPtr->slots[slot].settings = settings;
        g_FbMbWorkPtr->slots[slot].cache_info = settings + FB_MB_CACHE_INFO_OFF;
        g_FbMbWorkPtr->slots[slot].seg_addrs = settings + FB_MB_SEG_ADDRS_OFF;
        g_FbMbFileSerial = next_serial;
    }
    if (FB_U32_AT(g_FbMbWorkPtr->slots[slot].cache_info, 0x6c) && !FbMb_IsTaskThreadRunning()) {
        FbMb_StartTaskThread(g_FbMbWorkPtr->task_work);
        FbMb_InitCachePool(g_FbMbWorkPtr->cache_buf, 0x800);
    }
    g_FbMbWorkPtr->slots[slot].active = 1;
    g_FbMbWorkPtr->count++;
    FbOs_RestoreInterrupts(saved_irq);
    return 1;
}
