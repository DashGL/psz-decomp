// FUN_02078b3c - readable. matched: src/arm9/FUN_02078b3c.c
/* Populate an output area descriptor for the active quest area, or clear it if unavailable. */
#include <psz_gameplay_v4.h>

void QuestArea_ReadActiveDesc(void *out_desc)
{
    s8 *active_area = Gp4_QuestGetActiveAreaPtr();

    if (active_area) {
        s32 area_idx = active_area[1];
        void *record_tbl = Gp4_GetStageRecordTable(Gp4_GetStageDataMgr());
        if (record_tbl) {
            Gp4_StageReadRecordEntry(out_desc, record_tbl, area_idx);
            return;
        }
    }
    Gp4_QuestAreaClearDesc(out_desc);
}
