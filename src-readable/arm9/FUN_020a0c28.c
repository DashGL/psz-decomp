// FUN_020a0c28 - readable. matched: src/arm9/FUN_020a0c28.c
/* Resolve a localized NPC dialog line from either the rotating random pool, alternate bank, or primary bank. */
#include <psz_ui_v5.h>

void *NpcDialogBank_ResolveLine(NpcDialogBank *bank, s32 line_idx, s32 *out_chosen)
{
    void *msg_mgr = MsgTableMgr_GetInstance();
    s32 chosen_idx;
    s32 *remap;

    if (!msg_mgr)
        return 0;
    if (line_idx < 0) {
        if (bank->cursor >= g_NpcDialogPoolLimits[bank->pool_kind])
            bank->cursor = 0;
        chosen_idx = bank->cursor++;
        remap = bank->remap_table;
        if (remap)
            chosen_idx = remap[chosen_idx];
        *out_chosen = chosen_idx;
        return MsgTableMgr_LookupEntry(msg_mgr, bank->primary_slot, 1, chosen_idx);
    }
    if (line_idx >= NPC_DIALOG_ALT_OFFSET) {
        if (bank->alt_slot < 0)
            return 0;
        return MsgTableMgr_LookupEntry(msg_mgr, bank->alt_slot, 0, line_idx - NPC_DIALOG_ALT_OFFSET);
    }
    if (bank->primary_slot < 0)
        return 0;
    return MsgTableMgr_LookupEntry(msg_mgr, bank->primary_slot, 0, line_idx);
}
