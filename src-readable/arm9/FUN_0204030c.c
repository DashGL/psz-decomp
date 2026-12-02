// FUN_0204030c - readable. matched: src/arm9/FUN_0204030c.c
/* Free the stage sub-manager's dynamic array buffer and zero its pointer and element count. */
#include <psz_stage_ext.h>

void StageSubMgr_FreeArrayBuf(StageSubMgrExt *sub_mgr)
{
    psz_delete_array(sub_mgr->array_buf);
    sub_mgr->array_buf = 0;
    sub_mgr->array_count = 0;
}
