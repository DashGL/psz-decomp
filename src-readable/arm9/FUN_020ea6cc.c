// FUN_020ea6cc - readable. matched: src/arm9/FUN_020ea6cc.c
/* Load, CRC-verify, and repair or reformat the 4-page DWC NVRAM save buffer. */
#include "psz_arm9_final_d.h"

int FdDwcSave_LoadAndRepair(FdDwcSaveBuf *buffer)
{
    FdDwcSavePage *p, *q;
    int *vp, valid[4], changed;
    FdVs32 i;

    MI_CpuFill8(buffer, 0, FD_SAVE_BUF_SIZE);
    if (!FdDwcSave_CheckNvram(buffer))
        return -10001;
    FdCrc_InitTable16(buffer->crc_table, FD_SAVE_CRC16_POLY);
    if (!FdDwcSave_ReadPages(buffer))
        return -10001;

    MI_CpuFill8(valid, 0, sizeof(valid));
    i = 0;
    p = buffer->pages;
    q = buffer->pages;
    vp = valid;
    do {
        int k;
        u16 crc = FdCrc_Calc16(buffer->crc_table, p, FD_SAVE_PAGE_CRC_LEN);
        if (crc == p->crc && FdDwcSave_ValidatePage(q))
            *vp = 1;
        p++;
        q++;
        k = i;
        vp++;
        k++;
        i = k;
        if (k >= 3)
            break;
    } while (1);

    {
        u16 crc = FdCrc_Calc16(buffer->crc_table, &buffer->pages[3], FD_SAVE_PAGE_CRC_LEN);
        if (crc == buffer->pages[3].crc)
            valid[3] = 1;
    }

    if (valid[0] && valid[1] && valid[2] && valid[3]) {
        FdDwcSave_InitRandomSeed(buffer->pages[0].id);
        return 0;
    }
    if (!valid[0] && !valid[1] && !valid[2] && !valid[3]) {
        FdDwcSave_FormatAll(buffer);
        if (FdDwcSave_WritePages(buffer))
            return 0;
        return -10000;
    }
    if (!(valid[0] && valid[1]) && !(valid[2] && valid[3])) {
        FdDwcSave_FormatAll(buffer);
        if (FdDwcSave_WritePages(buffer))
            return 0;
        return -10000;
    }
    if (!valid[0] && !valid[1]) {
        FdDwcSave_FormatAll(buffer);
        if (FdDwcSave_WritePages(buffer))
            return -10003;
        return -10000;
    }

    if (!valid[0]) {
        FdDwcSave_ClearPage(buffer, 0);
        MI_CpuCopy8(buffer->pages[1].id, buffer->pages[0].id, 14);
        buffer->pages[0].flags = buffer->pages[1].flags;
    } else if (!valid[1]) {
        FdDwcSave_ClearPage(buffer, 1);
        MI_CpuCopy8(buffer->pages[0].id, buffer->pages[1].id, 14);
        buffer->pages[1].flags = buffer->pages[0].flags;
    }
    FdDwcSave_InitRandomSeed(buffer->pages[0].id);
    if (!valid[2])
        FdDwcSave_ClearPage(buffer, 2);
    if (!valid[3])
        FdMi_CpuClear16(0, &buffer->pages[3], FD_SAVE_PAGE_SIZE);

    changed = 0;
    {
        int *vp2;
        int j;
        j = 0;
        vp2 = valid;
        for (; j < 3; j++, vp2++) {
            if (!*vp2 && (buffer->pages[0].flags & (1 << j))) {
                buffer->pages[0].flags &= ~(1 << j);
                buffer->pages[1].flags = buffer->pages[0].flags;
                changed = 1;
            }
        }
    }
    if (!FdDwcSave_WritePages(buffer))
        return -10000;
    if (changed)
        return -10002;
    return 0;
}
