// FUN_02086db4 - readable. matched: src/arm9/FUN_02086db4.c
/* Allocate the SaveMgr singleton if needed and register the backup card error handler. */
#include <psz_save.h>

extern s32 g_SaveCardErrorState;
extern SaveMgr *g_SaveMgr;
extern const s32 g_SaveCardConfigSize;
extern const char g_SaveCardConfigData[];

void SaveMgr_Init(void)
{
    g_SaveCardErrorState = SAVE_CARD_ERR_UNSET;
    if (!g_SaveMgr) {
        SaveMgr *mgr = psz_new(SAVE_MGR_SIZE);

        if (mgr)
            mgr = SaveMgr_Ctor(mgr);
        g_SaveMgr = mgr;
    }
    BackupCard_Register(SAVE_CARD_SLOT_PARAM, SAVE_CARD_TYPE_PARAM,
                        g_SaveCardConfigData, g_SaveCardConfigSize,
                        SAVE_CARD_WORK_SIZE, SaveMgr_OnCardError);
}
