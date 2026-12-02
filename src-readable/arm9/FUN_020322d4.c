// FUN_020322d4 - readable. matched: src/arm9/FUN_020322d4.c
/* Load the quest .rel lookup table into QuestManager and resolve its symbol table. */
#include <psz_scene.h>

extern const char g_QuestRelTablePath[];

void QuestManager_LoadRelTable(QuestManager *mgr)
{
    u32 file_size = 0;
    void *raw_buf = File_LoadAligned(g_QuestRelTablePath, &file_size, SCENE_FILE_ALIGN);

    mgr->rel_raw_buf = raw_buf;
    mgr->rel_table = Rel_ResolveTable(raw_buf);
}
