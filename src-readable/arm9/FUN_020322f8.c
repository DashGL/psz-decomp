// FUN_020322f8 - readable. matched: src/arm9/FUN_020322f8.c
/* Clear QuestManager's resolved .rel table pointer and free its raw buffer. */
#include <psz_scene.h>

void QuestManager_UnloadRelTable(QuestManager *mgr)
{
    mgr->rel_table = 0;
    if (mgr->rel_raw_buf) {
        psz_delete_array(mgr->rel_raw_buf);
        mgr->rel_raw_buf = 0;
    }
}
