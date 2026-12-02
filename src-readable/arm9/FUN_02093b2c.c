// FUN_02093b2c - readable. matched: src/arm9/FUN_02093b2c.c
/* Look up a text string entry in the global message table using the bank reference's slot ID. */
#include <psz_ui_v4.h>

void *TextBankRef_GetEntry(TextBankRef *ref, s32 group_id, s32 entry_id)
{
    void *msg_mgr = MsgTableMgr_GetInstance();
    void *entry_ptr = 0;

    if (msg_mgr)
        entry_ptr = MsgTable_GetEntry(msg_mgr, ref->slot_id, group_id, entry_id);
    return entry_ptr;
}
