// FUN_02087604 - readable. matched: src/arm9/FUN_02087604.c
/* Handle fatal backup card errors by recording the error state and transitioning to state 15. */
#include <psz_save.h>

extern s32 g_SaveCardErrorState;

void SaveMgr_OnCardError(s32 ok_flag)
{
    if (g_SaveCardErrorState < 0) {
        s32 err_code = BackupCard_GetLastError();

        switch (err_code) {
        case SAVE_CARD_ERR_CODE_4:
        case SAVE_CARD_ERR_CODE_6:
        case SAVE_CARD_ERR_CODE_104:
        case SAVE_CARD_ERR_CODE_105:
            g_SaveCardErrorState = SAVE_CARD_ERR_FROM_OK(ok_flag);
            break;
        }
        if (g_SaveCardErrorState >= 0)
            GameStateManager_RequestTransition(GameStateManager_GetInstance(), SAVE_CARD_ERR_STATE_ID, 1);
    }
}
