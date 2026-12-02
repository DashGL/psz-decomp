// FUN_020a9734 - readable. matched: src/arm9/FUN_020a9734.c
/* Construct a PictoChat history buffer, allocate its 772-byte drawing array, and clear every slot. */
#include <psz_ui_v5.h>

PictoChatHistory *PictoChatHistory_Ctor(PictoChatHistory *hist, s32 max_entries)
{
    s32 entry_idx;

    hist->vtable = g_PictoChatHistVtable;
    hist->capacity = max_entries;
    hist->head_idx = 0;
    hist->entries = 0;
    hist->count = 0;
    hist->write_idx = 0;
    hist->flags = 0;
    hist->active = 1;
    hist->entries = VecPool_AllocArray(max_entries, PICTOCHAT_HISTORY_STRIDE, 0, PictoChatBuf_Init, 0);
    for (entry_idx = 0; entry_idx < max_entries; entry_idx++)
        PictoChatSlot_Clear(&hist->entries[entry_idx]);
    return hist;
}
