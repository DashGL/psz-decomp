// FUN_02045378 - readable. matched: src/arm9/FUN_02045378.c
// Loads item/middle_tex.narc and item/middle_dat.narc and registers effect slots 11..13.

#include <psz_effect.h>

extern char g_MiddleTexMountName[];
extern char g_MiddleTexNarcPath[];
extern char g_MiddleDatMountName[];
extern char g_MiddleDatNarcPath[];
extern EffectTexBufBlock g_EffectTexBufBlock;
extern EffectResHandles g_EffectMiddleTexHandles;
extern void *g_EffectMiddleTexBufs[];
extern EffectArchiveBank g_EffectArchiveBank;
extern EffectIndexRow g_EffectIndexTable[];
extern EffectBufRow g_EffectBufsTable[];
extern EffectResHandles g_EffectHandlesTable[];
extern EffectTexHandleTable g_EffectTexHandleTable;

void EffectBank_LoadMiddle(void) {
    NARCArchive *tex_arc = psz_new(sizeof(*tex_arc));
    NARCArchive *dat_arc;
    EffectIndexRow row;
    int i;
    int slot;

    if (tex_arc)
        tex_arc = NARC_Ctor(tex_arc, g_MiddleTexMountName, 0);
    if (tex_arc && NARC_LoadSync(tex_arc, g_MiddleTexNarcPath, 0)) {
        g_EffectTexBufBlock.middle_tex_buf = NARC_GetFileByIndex(tex_arc, 0);
        EffectRes_RegisterSet(&g_EffectMiddleTexHandles, g_EffectMiddleTexBufs, 0);
    }
    dat_arc = psz_new(sizeof(*dat_arc));
    if (dat_arc)
        dat_arc = NARC_Ctor(dat_arc, g_MiddleDatMountName, 0);
    g_EffectArchiveBank.slots[8] = dat_arc;
    if (dat_arc && NARC_LoadSync(dat_arc, g_MiddleDatNarcPath, 0)) {
        for (i = EFFECT_MIDDLE_START; i < EFFECT_MIDDLE_END; i++) {
            void **ptrs;
            row = g_EffectIndexTable[i];
            ptrs = g_EffectBufsTable[i].ptrs;
            for (slot = 0; slot < EFFECT_RES_SLOT_COUNT; slot++) {
                if (slot != 1 && row.indices[slot] >= 0) {
                    void *entry = NARC_GetFileByIndex(g_EffectArchiveBank.slots[8], row.indices[slot]);
                    if (slot < EFFECT_RES_SLOT_COUNT)
                        ptrs[slot] = entry;
                }
            }
            EffectRes_RegisterSet(&g_EffectHandlesTable[i], ptrs, 0);
            if (row.indices[1] >= 0)
                EffectRes_BindSharedTex(&g_EffectHandlesTable[i], g_EffectTexHandleTable.middle_tex_id);
        }
    }
    g_EffectArchiveBank.slots[2] = tex_arc;
}
