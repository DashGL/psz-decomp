// FUN_02074fc4 - readable. matched: src/arm9/FUN_02074fc4.c
/* Bind an object into a HandleTable slot, register its destroy callback, and return the packed handle. */
#include <psz_action_ui.h>

int HandleTable_BindSlot(HandleTable *table, void *obj, int slot_idx, int auto_release)
{
    if (obj && slot_idx != HANDLE_INVALID) {
        HandleSlot *entry = &table->slots[slot_idx];
        int encoded_handle;

        entry->object = obj;
        entry->flags |= HANDLE_SLOT_OCCUPIED;
        if (auto_release)
            entry->flags |= HANDLE_SLOT_AUTO_RELEASE;
        encoded_handle = (entry->generation << HANDLE_GEN_SHIFT) | slot_idx;
        HandleObj_BindDestroyCb(entry->object, ActionUi_FnPtr(HandleTable_OnObjDestroyed), table, encoded_handle);
        return encoded_handle;
    }
    return HANDLE_INVALID;
}
