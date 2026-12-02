// FUN_0204551c - readable. matched: src/arm9/FUN_0204551c.c
// Loads item/effect_tex.narc and item/effect_dat.narc and registers field effect slots 14..148.

#include <psz_effect.h>

extern char g_EffectTexMountName[];
extern char g_EffectTexNarcPath[];
extern char g_EffectDatMountName[];
extern char g_EffectDatNarcPath[];
extern EffectTexBufBlock g_EffectTexBufBlock;
extern EffectResHandles g_EffectFieldTexHandles;
extern void *g_EffectFieldTexBufs[];
extern EffectArchiveBank g_EffectArchiveBank;
extern EffectIndexRow g_EffectIndexTable[];
extern EffectBufRow g_EffectBufsTable[];
extern EffectResHandles g_EffectHandlesTable[];

void EffectBank_LoadField(void) {
    NARCArchive *tex_arc = psz_new(sizeof(*tex_arc));
    NARCArchive *dat_arc;
    EffectIndexRow row;
    int i;
    int slot;

    if (tex_arc)
        tex_arc = NARC_Ctor(tex_arc, g_EffectTexMountName, 0);
    if (tex_arc && NARC_LoadSync(tex_arc, g_EffectTexNarcPath, 0)) {
        g_EffectTexBufBlock.field_tex_buf = NARC_GetFileByIndex(tex_arc, 0);
        EffectRes_RegisterSet(&g_EffectFieldTexHandles, g_EffectFieldTexBufs, 0);
    }
    dat_arc = psz_new(sizeof(*dat_arc));
    if (dat_arc)
        dat_arc = NARC_Ctor(dat_arc, g_EffectDatMountName, 0);
    g_EffectArchiveBank.slots[7] = dat_arc;
    if (dat_arc && NARC_LoadSync(dat_arc, g_EffectDatNarcPath, 0)) {
        for (i = EFFECT_FIELD_START; i < EFFECT_TOTAL_COUNT; i++) {
            void **ptrs;
            row = g_EffectIndexTable[i];
            ptrs = g_EffectBufsTable[i].ptrs;
            for (slot = 0; slot < EFFECT_RES_SLOT_COUNT; slot++) {
                if (slot != 1 && row.indices[slot] >= 0) {
                    void *entry = NARC_GetFileByIndex(g_EffectArchiveBank.slots[7], row.indices[slot]);
                    if (slot < EFFECT_RES_SLOT_COUNT)
                        ptrs[slot] = entry;
                }
            }
            EffectRes_RegisterSet(&g_EffectHandlesTable[i], ptrs, 0);
            if (row.indices[1] >= 0)
                EffectRes_BindSharedTex(&g_EffectHandlesTable[i], g_EffectArchiveBank.field_tex_id);
        }
    }
    g_EffectArchiveBank.slots[6] = tex_arc;
}
