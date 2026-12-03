// FUN_02090894 - readable. matched: src/arm9/FUN_02090894.c
/* Initialize the audio bank controller, load state-specific sound banks, and bind the sequence table. */
#include "psz_game_v8.h"

G8SoundBankCtrl *SoundBankCtrl_Ctor(G8SoundBankCtrl *ctrl)
{
    void *alloc_ptr;
    int idx;
    int *seq_tbl;
    crt_clear(G8_AS_U8_PTR(ctrl), sizeof(ctrl->bank_handles));
    ctrl->seq_player = 0;
    ctrl->reserved_14 = 0;
    ctrl->sub_handler = 0;
    alloc_ptr = psz_new(4);
    if (alloc_ptr)
        alloc_ptr = G8SeqPlayer_Init(alloc_ptr);
    ctrl->seq_player = alloc_ptr;
    G8Audio_ConfigureMode(8);
    G8Audio_ConfigureChannels(0, 1, 4, 4);
    G8Audio_ConfigureMode(0x10);
    for (idx = 0; idx < 4; idx++)
        ctrl->bank_handles[idx] = -1;
    switch (GameStateManager_GetInstance()->curr_state) {
    case 0:
        alloc_ptr = G8SoundBankMgr_Get();
        ctrl->bank_handles[0] = G8SoundBankMgr_Load(alloc_ptr, g_G8SoundBankArgA[0], g_G8SoundBankArgA[4], 2);
        seq_tbl = g_G8SoundSeqTable0;
        break;
    case 3:
        seq_tbl = g_G8SoundSeqTable3;
        for (idx = 1; idx <= 2; idx++)
            ctrl->bank_handles[idx] = G8SoundBankMgr_Load(G8SoundBankMgr_Get(),
                                                          g_G8SoundBankArgA_Arr[idx], g_G8SoundBankArgB[idx], 2);
        break;
    case 4:
    case 5:
        seq_tbl = g_G8SoundSeqTable4;
        alloc_ptr = G8SoundBankMgr_Get();
        ctrl->bank_handles[3] = G8SoundBankMgr_Load(alloc_ptr, g_G8SoundBankArgA[3], g_G8SoundBankArgA[7], 2);
        alloc_ptr = psz_new(8);
        if (alloc_ptr)
            alloc_ptr = G8SoundSubHandler_Init(alloc_ptr);
        ctrl->sub_handler = alloc_ptr;
        break;
    default:
        seq_tbl = g_G8SoundSeqTableDefault;
        break;
    }
    G8SeqPlayer_BindTable(ctrl->seq_player, seq_tbl, 7, 4, 4);
    return ctrl;
}
