// FUN_02087658 - readable. matched: src/arm9/FUN_02087658.c
/* Lazily allocate the SaveBufMgr object and clear all four save buffer metadata slots. */
#include <psz_save.h>

extern SaveBufState g_SaveBufState;
extern s32 g_SaveBufMeta[SAVE_BUF_SLOT_COUNT];
extern const u32 g_SaveBufMgrVtable;

void SaveBufMgr_Init(void)
{
    s32 slot_idx;

    if (!g_SaveBufState.obj) {
        SaveBufMgrObj *mgr_obj = psz_new(sizeof(SaveBufMgrObj));

        if (mgr_obj)
            mgr_obj->vtable = &g_SaveBufMgrVtable;
        g_SaveBufState.obj = mgr_obj;
    }
    for (slot_idx = 0; slot_idx < SAVE_BUF_SLOT_COUNT; slot_idx++)
        g_SaveBufMeta[slot_idx] = 0;
    g_SaveBufState.active_flag = 0;
}
