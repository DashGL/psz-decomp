// FUN_020870c8 - readable. matched: src/arm9/FUN_020870c8.c
/* Zero the 3444-byte save data body buffer and re-initialize its default structure. */
#include <psz_gameplay_v3.h>

void SaveMgr_ClearSaveBody(SaveMgr *save_mgr)
{
    GP3_FILL_FAST_ZERO(save_mgr->save_body, SAVE_DATA_BLOCK_BYTES);
    Gp3_SaveBodyReset(save_mgr->save_body);
}
