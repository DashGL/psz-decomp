// FUN_02045490 - readable. matched: src/arm9/FUN_02045490.c
// Unregisters effect slots 11..13 and deletes the middle_dat and middle_tex NARCs.

#include <psz_effect.h>

extern "C" {
extern EffectResHandles g_EffectMiddleTexHandles;
extern void *g_EffectMiddleTexBufs[];
extern EffectResHandles g_EffectHandlesTable[];
extern EffectBufRow g_EffectBufsTable[];
extern EffectArchiveBank g_EffectArchiveBank;

void EffectBank_UnloadMiddle(void) {
    int i;
    int j;

    EffectRes_UnregisterSet(&g_EffectMiddleTexHandles);
    for (i = 0; i < EFFECT_RES_SLOT_COUNT; i++)
        g_EffectMiddleTexBufs[i] = 0;
    for (i = EFFECT_MIDDLE_START; i < EFFECT_MIDDLE_END; i++) {
        g_EffectHandlesTable[i].tex_id = EFFECT_HANDLE_NONE;
        EffectRes_UnregisterSet(&g_EffectHandlesTable[i]);
        for (j = 0; j < EFFECT_RES_SLOT_COUNT; j++)
            g_EffectBufsTable[i].ptrs[j] = 0;
    }
    if (g_EffectArchiveBank.slots[8]) {
        delete g_EffectArchiveBank.slots[8];
        g_EffectArchiveBank.slots[8] = 0;
    }
    if (g_EffectArchiveBank.slots[2]) {
        delete g_EffectArchiveBank.slots[2];
        g_EffectArchiveBank.slots[2] = 0;
    }
}
}
