// FUN_02093b08 - readable. matched: src/arm9/FUN_02093b08.c
/* Release a text bank reference's slot from the global message table manager and free the object. */
#include <psz_ui_v4.h>

TextBankRef *TextBankRef_Delete(TextBankRef *ref)
{
    void *msg_mgr;

    ref->vtable = g_TextBankRefVtable;
    msg_mgr = MsgTableMgr_GetInstance();
    if (msg_mgr)
        MsgTable_ReleaseSlot(msg_mgr, ref->slot_id);
    psz_delete(ref);
    return ref;
}
