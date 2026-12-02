// FUN_02093abc - readable. matched: src/arm9/FUN_02093abc.c
/* Construct a text bank reference and bind it to a slot in the global message table manager. */
#include <psz_ui_v4.h>

TextBankRef *TextBankRef_Ctor(TextBankRef *ref, const void *res_path, u32 key)
{
    MsgTableEntry **msg_mgr;

    ref->vtable = g_TextBankRefVtable;
    ref->slot_id = TEXT_BANK_SLOT_NONE;
    msg_mgr = MsgTableMgr_GetInstance();
    if (msg_mgr)
        ref->slot_id = MsgTable_LoadOrFindSlot(msg_mgr, res_path, key);
    return ref;
}
