// FUN_020a73e8 - readable. matched: src/arm9/FUN_020a73e8.c
/* Select a PictoChat gallery slot, loading its saved file or clearing the slot, and transition the gallery UI. */
#include <psz_ui_v5.h>

void PictoChatGallery_SelectSlot(PictoChatGalleryUi *gallery, s32 slot_delta)
{
    char path_buf[PICTOCHAT_PATH_BUF_BYTES];
    PictoChatSlotEntry *slot_entry;

    g_PictoChatSlotCursor[1] = slot_delta + gallery->bank->page_offset;
    slot_entry = PictoChatGallery_GetSlotPtr(gallery->bank, g_PictoChatSlotCursor[1]);
    if (gallery->gallery_mode == PICTOCHAT_GALLERY_MODE_FILE) {
        crt_snprintf(path_buf, PICTOCHAT_PATH_BUF_BYTES, g_PictoChatFileFmt, g_PictoChatSlotCursor[1]);
        SaveFile_LoadPictoSlot(path_buf, slot_entry);
        slot_entry->meta_byte = 0;
    } else
        PictoChatSlot_Clear(slot_entry);
    gallery->bank->dirty_flag = 1;
    gallery->cursor_state = 0;
    PictoChatGallery_SetTabState(gallery, 2);
    PictoChatGallery_SelectIndex(gallery, PICTOCHAT_SLOT_NONE);
    PictoChatGallery_SetCallback(gallery, PictoChatGallery_OnSlotReady);
}
