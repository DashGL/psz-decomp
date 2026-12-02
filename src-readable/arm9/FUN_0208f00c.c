// FUN_0208f00c - readable. matched: src/arm9/FUN_0208f00c.c
/* Free all 17 optional message bank payloads and their wrapper records in MsgMgr. */
#include <psz_msg_ui.h>

void MsgMgr_DestroyBanks(MsgMgr *mgr)
{
    s32 bank_idx;

    for (bank_idx = 0; bank_idx < MSG_MGR_BANK_COUNT; bank_idx++) {
        if (mgr->banks[bank_idx]) {
            u8 *payload = mgr->banks[bank_idx]->buffer;

            if (payload) {
                if (payload) {
                    psz_delete_array(payload);
                    mgr->banks[bank_idx]->buffer = 0;
                }
            }
            if (mgr->banks[bank_idx]) {
                psz_delete(mgr->banks[bank_idx]);
                mgr->banks[bank_idx] = 0;
            }
        }
    }
}
