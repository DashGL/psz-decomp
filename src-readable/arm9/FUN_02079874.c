// FUN_02079874 - readable. matched: src/arm9/FUN_02079874.c
/* Format a quest resource path, allocate an aligned buffer, and start async or sync loading. */
#include <psz_gameplay_v5.h>

void QuestResLoader_BeginLoad(QuestResLoader *loader)
{
    char path_buf[QUEST_RES_PATH_BUF_SIZE];
    s32 file_size;

    QuestResLoader_FormatPath(loader, path_buf);
    file_size = FileSys_GetFileSize(path_buf);
    if (file_size > 0) {
        loader->data_buf = Heap_AllocAligned(loader->heap_id, file_size, QUEST_RES_ALIGN);
        if (loader->data_buf) {
            if (loader->load_flags & 1) {
                if (FileSys_LoadAsync(path_buf, loader->data_buf, QuestResLoader_OnAsyncDone, loader))
                    loader->load_state = 2;
            } else {
                FileSys_LoadSync(path_buf, loader->data_buf);
                loader->parsed_handle = FileSys_ParseArchive(loader->data_buf);
                loader->load_state = 0;
                QuestMgr_OnResLoaded(loader->parsed_handle);
            }
        }
    }
}
