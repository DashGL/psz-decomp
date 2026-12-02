// FUN_02050994 - readable. matched: src/arm9/FUN_02050994.c
/* Look up a message entry through the global MsgMgr using the Mag manager's bank handle. */
#include <psz_gameplay_v2.h>

void *MagMgr_QueryMsgEntry(MagMgrObj *mag_mgr, s32 entry_id, void *out_buf)
{
    if (mag_mgr->msg_bank_id >= 0) {
        void *msg_mgr = Gp2_MsgMgrGetInstance();
        if (msg_mgr)
            return Gp2_MsgMgrGetEntry(msg_mgr, mag_mgr->msg_bank_id, entry_id, out_buf);
    }
    return 0;
}
